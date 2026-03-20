/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once
#include "aidl/amazon/hardware/farfield/BnFarfield.h"
#include "aidl/amazon/hardware/farfield/WakewordModel.h"
#include "audio_source_interface.h"
#include <android/binder_interface_utils.h>
#include <atomic>
#include <mutex>
#include <thread>
#include <vector>
#include <unordered_map>
#include "LedAnimationManager.h"
#include "UEventMonitor.h"

namespace aidl {
namespace amazon {
namespace hardware {
namespace farfield {

class Farfield : public BnFarfield {
public:
  Farfield();
   ~Farfield() override;

  // Start the audio stream
  ndk::ScopedAStatus startStream(bool* _aidl_return) override;

  // Stop the audio stream
  ndk::ScopedAStatus stopStream(bool* _aidl_return) override;

  // Read audio data into buffer
  ndk::ScopedAStatus readAudioData(std::vector<uint8_t> *audioData,
                                   int32_t bufferSize,
                                   ReadResult* _aidl_return) override;
  // Set LED animation pattern
  ndk::ScopedAStatus setLedPattern(const std::string& patternName) override;

  // Register for mute status notifications
  ndk::ScopedAStatus registerMuteListener(
      const std::shared_ptr<IFarfieldMuteListener>& listener) override;

  // Unregister mute listener
  ndk::ScopedAStatus unregisterMuteListener(
      const std::shared_ptr<IFarfieldMuteListener>& listener) override;

  // Check if voice wakeup feature is supported by hardware
  ndk::ScopedAStatus isVoiceWakeupSupported(bool* _aidl_return) override;

  // Set voice wakeup feature enabled or disabled
  ndk::ScopedAStatus setVoiceWakeupEnabled(bool enabled, bool* _aidl_return) override;

  // Load wakeword model data to the driver
  ndk::ScopedAStatus loadWakewordModel(const WakewordModel& model, bool* _aidl_return) override;

private:
  ::farfield::AudioSourceInterface *audio_source_{nullptr};
  struct audio_stream_in asr_ref_interleaved_stream_;

  // Voice wakeup uevent monitoring
  UEventMonitor uevent_monitor_;
  std::thread uevent_thread_;
  std::atomic<bool> uevent_monitoring_{false};

  void monitorVoiceWakeupUEventLoop();
  void handleVoiceWakeupUEvent(const std::vector<std::string>& message);

  // Status flags - bitfield for various status conditions
  // Bit 0: Voice wakeup occurred
  std::atomic<int32_t> status_flags_{0};

  // For mute listener handling
  std::mutex listener_mutex_;
  std::unordered_map<IFarfieldMuteListener*,
    std::shared_ptr<IFarfieldMuteListener>> mute_listeners_;

  // Mute detection using sysfs + inotify
  std::thread inotify_thread_;
  std::atomic<bool> monitor_running_{false};
  int inotify_fd_{-1};
  int watch_fd_{-1};

  void monitorMuteInotifyLoop();
  void handleMuteStateChange();
  bool readMuteStateFromSysfs();

  // Internal helper to notify all listeners
  void notifyMuteStateChanged(bool muted);

  // Mute state tracking
  std::atomic<bool> is_muted_{false};
  std::mutex mute_state_mutex_;

  // Led
  LedAnimationManager led_manager_;
};

} // namespace farfield
} // namespace hardware
} // namespace amazon
} // namespace aidl
