/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#include "Farfield.h"
#include <cstring>
#include <android-base/logging.h>
#include <android-base/properties.h>
#include <android-base/threads.h>
#include <sys/inotify.h>
#include <unistd.h>
#include <fstream>
#include <errno.h>

#define LOG_TAG "Farfield"

// Sysfs path for mute state
constexpr const char* kMuteSysfsPath = "/sys/class/mic_mute/mute_state/state";

// Led
constexpr const char* kAnimationDir = "/vendor/etc/led-resources";

// Voice wakeup uevent device path configuration
//   - Set via system property: "ro.vendor.voice_wakeup.devpath"
//   - Default fallback: "/devices/virtual/voice_access/voicewakeup_uevent_notifier"
constexpr const char* kVoiceWakeupDevPathProperty = "ro.vendor.voice_wakeup.devpath";
constexpr const char* kDefaultVoiceWakeupDevPath = "/devices/virtual/voice_access/voicewakeup_uevent_notifier";

// UEvent field prefixes
constexpr const char* kUeventActionPrefix = "ACTION=";
constexpr const char* kUeventUserDataPrefix = "USER_DATA=";

constexpr size_t kBytesPerSample = 2; // 16-bit PCM
constexpr size_t kChannelCount = 2; // ASR + REF

namespace aidl {
namespace amazon {
namespace hardware {
namespace farfield {

Farfield::Farfield()
  : led_manager_(kAnimationDir) {
  // Start inotify monitoring thread
  inotify_thread_ = std::thread(&Farfield::monitorMuteInotifyLoop, this);

  // Get voice wakeup device path from system property, fallback to default
  std::string devpath = android::base::GetProperty(kVoiceWakeupDevPathProperty, kDefaultVoiceWakeupDevPath);
  std::string devpath_filter = "DEVPATH=" + devpath;

  LOG(INFO) << "Voice wakeup device path configured: " << devpath;

  // Initialize and start uevent monitoring for voice wakeup
  if (uevent_monitor_.init()) {
    // Filter by DEVPATH
    uevent_monitor_.addMatch(devpath_filter);

    uevent_monitoring_ = true;
    uevent_thread_ = std::thread(&Farfield::monitorVoiceWakeupUEventLoop, this);
    LOG(INFO) << "Voice wakeup uevent monitoring started for: " << devpath_filter;
  } else {
    LOG(ERROR) << "Failed to initialize uevent monitor for voice wakeup";
  }
}

Farfield::~Farfield() {
  // Stop the inotify monitoring thread
  monitor_running_ = false;

  if (watch_fd_ >= 0) {
    inotify_rm_watch(inotify_fd_, watch_fd_);
  }
  if (inotify_fd_ >= 0) {
    close(inotify_fd_);
  }

  if (inotify_thread_.joinable()) {
    inotify_thread_.join();
  }

  // Stop the uevent monitoring thread
  uevent_monitoring_ = false;
  uevent_monitor_.terminate();

  if (uevent_thread_.joinable()) {
    uevent_thread_.join();
  }

  // Clear mute listeners
  // No mutex needed here because the object is being destructed. If there are
  // any outstanding calls on this object, that would indicate a lifecycle bug
  // that must be fixed at the caller level.
  mute_listeners_.clear();
}

ndk::ScopedAStatus Farfield::startStream(bool* _aidl_return) {
  if (audio_source_ == nullptr) {
    audio_source_ = ::farfield::AudioSourceInterface::GetInstance();
    if (audio_source_ == nullptr) {
      LOG(ERROR) << "Failed to get AudioSource";
      *_aidl_return = false;
      return ndk::ScopedAStatus::fromServiceSpecificError(-1);
    }
  }

  // Open the interleaved stream and flush buffers to ensure fresh data
  if (!audio_source_->OpenInterleavedAsrRef(&asr_ref_interleaved_stream_)) {
    LOG(ERROR) << "Failed to open interleaved ASR+REF stream";
    *_aidl_return = false;
    return ndk::ScopedAStatus::fromServiceSpecificError(-1);
  }

  LOG(INFO) << "Interleaved ASR+REF stream started with fresh buffers";
  *_aidl_return = true;
  return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus Farfield::stopStream(bool* _aidl_return) {
  if (audio_source_ != nullptr) {
    audio_source_->CloseInterleavedAsrRef();
    LOG(INFO) << "Interleaved ASR+REF stream stopped";
  }

  *_aidl_return = true;
  return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus
Farfield::readAudioData(std::vector<uint8_t> *audioData,
                               int32_t bufferSize,
                               ReadResult* _aidl_return) {
  LOG(VERBOSE) << "Reading interleaved ASR + REF audio data: bufferSize=" << bufferSize;

  if (audioData == nullptr || _aidl_return == nullptr) {
    LOG(ERROR) << "Invalid input parameters";
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  _aidl_return->bytesRead = 0;

  // Atomically read and clear status flags
  _aidl_return->statusFlags = status_flags_.exchange(0);
  if (_aidl_return->statusFlags != 0) {
    LOG(INFO) << "Status flags detected: 0x" << std::hex << _aidl_return->statusFlags << std::dec;
    if (_aidl_return->statusFlags & STATUS_VOICE_WAKEUP_OCCURRED) {
      LOG(INFO) << "Voice wakeup flag cleared";
    }
  }

  // Check alignment
  uintptr_t addr = reinterpret_cast<uintptr_t>(audioData->data());
  if (addr % 2) {
    LOG(ERROR) << "Invalid buffer alignment";
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  // Validate buffer size
  if (static_cast<size_t>(bufferSize) > audioData->size()) {
    LOG(ERROR) << "Invalid buffer size: " << bufferSize;
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  size_t bytesPerSample = kBytesPerSample;
  size_t frameSize = bytesPerSample * kChannelCount;

  if (bufferSize % frameSize != 0) {
    LOG(ERROR) << "bufferSize " << bufferSize << " not aligned to frame size " << frameSize;
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }


  if (audio_source_ == nullptr) {
    LOG(ERROR) << "AudioSource not initialized - call startStream() first";
    std::fill(audioData->begin(), audioData->begin() + bufferSize, 0);
    return ndk::ScopedAStatus::fromServiceSpecificError(-1);
  }

  // Read interleaved data
  ssize_t bytesRead = asr_ref_interleaved_stream_.read(&asr_ref_interleaved_stream_, audioData->data(), bufferSize);

  if (bytesRead < 0) {
    LOG(ERROR) << "Failed to read interleaved audio data: " << bytesRead;
    return ndk::ScopedAStatus::fromServiceSpecificError(-1);
  }

  _aidl_return->bytesRead = bytesRead;
  LOG(VERBOSE) << "Output " << _aidl_return->bytesRead << " bytes of interleaved audio";
  return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus Farfield::setLedPattern(const std::string& patternName) {
  LOG(INFO) << "setLedPattern called with: " << patternName;

  // Lock to prevent race conditions with mute state transitions
  // This ensures LED patterns don't interfere with mute state LED indication
  std::lock_guard<std::mutex> lock(mute_state_mutex_);

  // If muted, block all patterns except "mute" to maintain mute indication
  if (is_muted_.load()) {
    if (patternName != "mute") {
      LOG(INFO) << "Device is muted, blocking LED pattern: " << patternName;
      return ndk::ScopedAStatus::ok(); // Don't play the pattern, but return success
    }
  }

  if (!led_manager_.PlayAnimation(patternName)) {
    LOG(ERROR) << "Failed to play LED animation: " << patternName;
    return ndk::ScopedAStatus::fromServiceSpecificError(-1);
  }

  return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus Farfield::registerMuteListener(
    const std::shared_ptr<IFarfieldMuteListener>& listener) {
  if (listener == nullptr) {
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  {
    std::lock_guard<std::mutex> lock(listener_mutex_);
    mute_listeners_[listener.get()] = listener;
    LOG(INFO) << "Mute listener registered. Total: " << mute_listeners_.size();
  }

  return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus Farfield::unregisterMuteListener(
    const std::shared_ptr<IFarfieldMuteListener>& listener) {
  std::lock_guard<std::mutex> lock(listener_mutex_);
  size_t erased = mute_listeners_.erase(listener.get());
  if (erased > 0) {
    LOG(INFO) << "Mute listener unregistered. Remaining: " << mute_listeners_.size();
  }

  return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus Farfield::isVoiceWakeupSupported(bool* _aidl_return) {
  LOG(INFO) << "isVoiceWakeupSupported called";

  if (_aidl_return == nullptr) {
    LOG(ERROR) << "Invalid output parameter";
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  if (audio_source_ == nullptr) {
    audio_source_ = ::farfield::AudioSourceInterface::GetInstance();
    if (audio_source_ == nullptr) {
      LOG(ERROR) << "Failed to get AudioSource - cannot check voice wakeup support";
      *_aidl_return = false;
      return ndk::ScopedAStatus::fromServiceSpecificError(-1);
    }
  }

  bool isSupported = audio_source_->IsVoiceWakeupSupported();
  LOG(INFO) << "Voice wakeup support: " << (isSupported ? "supported" : "not supported");
  *_aidl_return = isSupported;
  return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus Farfield::setVoiceWakeupEnabled(bool enabled, bool* _aidl_return) {
  LOG(INFO) << "setVoiceWakeupEnabled called with enabled=" << (enabled ? "true" : "false");

  if (_aidl_return == nullptr) {
    LOG(ERROR) << "Invalid output parameter";
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  if (audio_source_ == nullptr) {
    audio_source_ = ::farfield::AudioSourceInterface::GetInstance();
    if (audio_source_ == nullptr) {
      LOG(ERROR) << "Failed to get AudioSource - cannot configure voice wakeup";
      *_aidl_return = false;
      return ndk::ScopedAStatus::fromServiceSpecificError(-1);
    }
  }

  // First check if voice wakeup is supported by hardware
  bool isSupported = audio_source_->IsVoiceWakeupSupported();

  if (!isSupported) {
    LOG(WARNING) << "Voice wakeup feature is not supported by hardware";
    *_aidl_return = false;
    return ndk::ScopedAStatus::fromServiceSpecificError(-1);
  }

  // Attempt to enable/disable voice wakeup using tinymix commands
  bool success = audio_source_->SetVoiceWakeupEnabled(enabled);

  if (!success) {
    LOG(ERROR) << "Failed to " << (enabled ? "enable" : "disable") << " voice wakeup";
    *_aidl_return = false;
    return ndk::ScopedAStatus::fromServiceSpecificError(-1);
  }

  LOG(INFO) << "Voice wakeup " << (enabled ? "enabled" : "disabled") << " successfully";
  *_aidl_return = true;
  return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus Farfield::loadWakewordModel(const WakewordModel& model, bool* _aidl_return) {
  LOG(INFO) << "loadWakewordModel called: name='" << model.modelName
            << "', size=" << model.modelSize << " bytes";

  if (_aidl_return == nullptr) {
    LOG(ERROR) << "Invalid output parameter";
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  // Validate input parameters
  if (model.modelName.empty()) {
    LOG(ERROR) << "Invalid model name: empty";
    *_aidl_return = false;
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  if (model.modelSize <= 0) {
    LOG(ERROR) << "Invalid model size: " << model.modelSize;
    *_aidl_return = false;
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  if (static_cast<size_t>(model.modelSize) > model.modelData.size()) {
    LOG(ERROR) << "Model size " << model.modelSize << " exceeds provided data size " << model.modelData.size();
    *_aidl_return = false;
    return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
  }

  // Get AudioSource instance
  if (audio_source_ == nullptr) {
    audio_source_ = ::farfield::AudioSourceInterface::GetInstance();
    if (audio_source_ == nullptr) {
      LOG(ERROR) << "Failed to get AudioSource - cannot load wakeword model";
      *_aidl_return = false;
      return ndk::ScopedAStatus::fromServiceSpecificError(-1);
    }
  }

  // Use simplified AudioSource interface to load the wakeword model
  // Pass composite model name directly (e.g., "U_50k_CC.en-US.alexa")
  bool success = audio_source_->LoadWakewordModel(
      model.modelName.c_str(),    // Composite name: "U_50k_CC.en-US.alexa"
      model.modelData.data(),
      model.modelSize);

  if (!success) {
    LOG(ERROR) << "Failed to load wakeword model '" << model.modelName
               << "' through AudioSource";
    *_aidl_return = false;
    return ndk::ScopedAStatus::fromServiceSpecificError(-1);
  }

  LOG(INFO) << "Successfully loaded wakeword model '" << model.modelName
            << "' (" << model.modelSize << " bytes)";
  *_aidl_return = true;
  return ndk::ScopedAStatus::ok();
}

void Farfield::monitorMuteInotifyLoop() {
  // Initialize inotify
  inotify_fd_ = inotify_init();
  if (inotify_fd_ < 0) {
    LOG(ERROR) << "Failed to initialize inotify: " << strerror(errno);
    return;
  }

  // Add watch for mute sysfs node
  watch_fd_ = inotify_add_watch(inotify_fd_, kMuteSysfsPath, IN_MODIFY);
  if (watch_fd_ == -1) {
    LOG(ERROR) << "Failed to add inotify watch for " << kMuteSysfsPath
               << ": " << strerror(errno);
    close(inotify_fd_);
    return;
  }

  LOG(INFO) << "Started inotify monitoring of " << kMuteSysfsPath;
  monitor_running_ = true;

  // Read initial state
  handleMuteStateChange();

  // Monitor for changes
  // Buffer needs to be large enough for at least one event
  char buffer[sizeof(struct inotify_event) + NAME_MAX + 1];
  while (monitor_running_) {
    int length = read(inotify_fd_, buffer, sizeof(buffer));
    if (length < 0) {
      if (errno == EINTR) {
        continue; // Interrupted by signal, continue
      }
      LOG(ERROR) << "inotify read failed: " << strerror(errno);
      break;
    }

    if (length == 0) {
      // No more events to read (e.g., fd was closed)
      LOG(INFO) << "No more inotify events available";
      break;
    }

    // Process events
    LOG(INFO) << "Mute sysfs node modified, checking state";
    handleMuteStateChange();
  }

  LOG(INFO) << "Inotify monitoring thread exiting";
}

bool Farfield::readMuteStateFromSysfs() {
  std::ifstream file(kMuteSysfsPath);
  if (!file.is_open()) {
    LOG(ERROR) << "Failed to open " << kMuteSysfsPath;
    return false;
  }

  int state;
  file >> state;
  if (file.fail()) {
    LOG(ERROR) << "Failed to read mute state from " << kMuteSysfsPath;
    return false;
  }

  return (state != 0);
}

void Farfield::handleMuteStateChange() {
  bool new_mute_state = readMuteStateFromSysfs();
  bool old_mute_state = is_muted_.load();

  if (new_mute_state != old_mute_state) {
    LOG(INFO) << "Mute state changed: " << (new_mute_state ? "MUTED" : "UNMUTED");
    notifyMuteStateChanged(new_mute_state);
  }
}

void Farfield::notifyMuteStateChanged(bool muted) {
  // Update mute state and handle LED logic
  // Lock ensures no LED pattern changes can occur during mute state transition
  // This guarantees the mute LED indication won't be overridden by concurrent setLedPattern calls
  {
    std::lock_guard<std::mutex> mute_lock(mute_state_mutex_);
    is_muted_.store(muted);

    if (muted) {
      // Force RED LED on mute
      LOG(INFO) << "Mute ON: Forcing RED LED";
      led_manager_.PlayAnimation("mute");
    } else {
      // Clear RED LED on unmute
      LOG(INFO) << "Mute OFF: Clearing RED LED";
      led_manager_.PlayAnimation("off");
    }
  }

  // Notify all registered listeners
  std::lock_guard<std::mutex> lock(listener_mutex_);
  for (const auto& [_, listener] : mute_listeners_) {
    if (listener) {
      auto status = listener->onMuteStateChanged(muted);
      if (!status.isOk()) {
        LOG(WARNING) << "Mute listener callback failed: " << status.getMessage();
      }
    }
  }
}

void Farfield::monitorVoiceWakeupUEventLoop() {
  LOG(INFO) << "Voice wakeup uevent monitoring thread started";

  std::vector<std::string> message;
  while (uevent_monitoring_) {
    if (uevent_monitor_.waitForNextEvent(&message)) {
      handleVoiceWakeupUEvent(message);
    } else {
      // Monitoring was terminated or error occurred
      break;
    }
  }

  LOG(INFO) << "Voice wakeup uevent monitoring thread exiting";
}

void Farfield::handleVoiceWakeupUEvent(const std::vector<std::string>& message) {
  LOG(INFO) << "Received voice wakeup uevent with " << message.size() << " fields";

  // Log the entire uevent for debugging
  for (const auto& field : message) {
    LOG(VERBOSE) << "UEvent field: " << field;
  }

  // UEventMonitor filtered by DEVPATH only, so we need to check ACTION here
  // Extract ACTION and USER_DATA fields
  std::string action;
  std::string user_data;

  for (const auto& field : message) {
    if (field.find(kUeventActionPrefix) == 0) {
      action = field.substr(strlen(kUeventActionPrefix));
    } else if (field.find(kUeventUserDataPrefix) == 0) {
      user_data = field.substr(strlen(kUeventUserDataPrefix));
    }
  }

  // Handle different actions for voice wakeup device
  if (action == "online") {
    // Voice wakeup detected - set STATUS_VOICE_WAKEUP_OCCURRED flag
    if (!user_data.empty()) {
      LOG(INFO) << "Voice wakeup detected with user data: " << user_data;
    } else {
      LOG(INFO) << "Voice wakeup detected from low power state";
    }

    // Set voice wakeup flag using atomic OR operation
    int32_t old_flags = status_flags_.fetch_or(STATUS_VOICE_WAKEUP_OCCURRED);
    LOG(INFO) << "Voice wakeup flag set (0x" << std::hex << STATUS_VOICE_WAKEUP_OCCURRED
              << "), previous flags: 0x" << old_flags << std::dec;
  } else if (action == "offline") {
    // Handle offline action if needed in the future
    LOG(INFO) << "Voice wakeup device went offline";
  } else {
    LOG(WARNING) << "Received unexpected action for voice wakeup device: " << action;
  }
}

} // namespace farfield
} // namespace hardware
} // namespace amazon
} // namespace aidl
