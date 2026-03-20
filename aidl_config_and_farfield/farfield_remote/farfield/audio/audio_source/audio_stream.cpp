/*
 * Copyright (c) 2023 - 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "audio_stream.h"

#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <fstream>
#include <memory>
#include <mutex>
#include <thread>

#include <android-base/file.h>
#include <android-base/macros.h>
#include <android-base/stringprintf.h>
#include <android-base/strings.h>
#include <cutils/properties.h>
#include <sys/resource.h>
#include <pthread.h>
#include <cutils/sched_policy.h>
#include <utils/ThreadDefs.h>
#include <utils/AndroidThreads.h>

#include "audio_reader.h"
#include "audio_processor.h"
#include "circular_buffer.h"
#include "misc_utils.h"

#undef LOG_TAG
#define LOG_TAG "ff_audio_stream"

namespace farfield {
namespace {

constexpr ::std::chrono::milliseconds kPeriodSizeMs(16);
constexpr int kReaderPeriodCount = 150;

uint32_t idme_get_fos_flags() {
    ::std::string value;
    if (!android::base::ReadFileToString(::std::string(kFosFlagsFilePath), &value)) return 0;
    return ::std::stoul(value, nullptr, 16);
}

bool check_data_collection_enabled() {
    if (property_get_bool("persist.vendor.ff.data.collection.enable", 0)
#ifndef ENABLE_AUDIO_CAPTURE
        && (idme_get_fos_flags() & kFosFlagsAdbRoot)
#endif
            ) {
        ALOGI("Far-Field Data Collection Enabled");
        return true;
    }
    ALOGI("Far-Field Data Collection Disabled");
    return false;
}

// This is used to disable reading data from driver. Fake samples are fed to up-layer.
bool check_reader_enabled() {
    ::std::string value;
    if (!property_get_bool("persist.vendor.ff.reader.enable", 1) ||
        (android::base::ReadFileToString(::std::string(kBootModeFilePath), &value) &&
         ::std::stoi(value) == kDiagMode)) {
        ALOGI("Far-Field audio reader disabled");
        return false;
    }

    ALOGI("Far-Field audio reader enabled");
    return true;
}

FfmType get_ffm_type() {
    ::std::string idme_data;
    if (android::base::ReadFileToString(kIdmeOemData, &idme_data)) {
        if (idme_data.find("dsp=mt8570") != ::std::string::npos) {
            return kMt8570;
        }

        if (idme_data.find("dsp=none") != ::std::string::npos) {
            return kDspless;
        }
    }
    return kDspless;
}

void get_alsa_card_device_id(int* card_id, int* device_id) {
    ::std::string card_name;
    ::std::string file_name;

    FfmType ffm_type = get_ffm_type();

    switch (ffm_type) {
        case kMt8570:
            card_name = kMt8570CardName;
            *device_id = 0;
            if (check_data_collection_enabled()) {
                *device_id = kMt8570DcDeviceId;
            }
            break;
        case kDspless:
            ALOGI("Use voicesdk sound card %d", kVoiceSdkCardId);
            *card_id = kVoiceSdkCardId;
            *device_id = kVoiceSdkDeviceId;
            return;
        default:
            ALOGE("There is no FFM on this device!");
            *card_id = kVoiceSdkCardId;
            *device_id = kVoiceSdkDeviceId;
            return;
    }

    if (!card_name.empty()) {
        for (int i = 0; i < kMaxAlsaCardId; i++) {
            ::std::string id;
            if (android::base::ReadFileToString(
                    android::base::StringPrintf("/proc/asound/card%d/id", i), &id) &&
                android::base::StartsWith(id, card_name)) {
                ALOGI("Found sound card id:%d", i);
                *card_id = i;
                return;
            }
        }
    }
    ALOGE("Cannot find sound card!");
    return;
}

void generate_audio_config(::std::vector<FfAudioConfig>& in_config,
                           ::std::vector<FfAudioConfig>& out_config) {
    FfmType ffm_type = get_ffm_type();

    switch (ffm_type) {
        case kMt8570:
            if (check_data_collection_enabled()) {
                in_config = kDataCollectionInConfig;
                out_config = kDataCollectionOutConfig;
            } else {
                in_config = kDspNormalInConfig;
                out_config = kNormalOutConfig;
            }
            break;
        case kDspless:
            in_config = kDsplessInConfig;
            out_config = kNormalOutConfig;
            break;

        default:
            in_config = kDsplessInConfig;
            out_config = kNormalOutConfig;
            ALOGE("No valid FFM to generate audio config!");
            break;
    }
}

}  // namespace

struct AudioStream::Impl {
    Impl()
        : asr_buffer(kCircularBufferSizeSamples),
          ref_buffer(kCircularBufferSizeSamples),
          voice_comm_buffer(kMaxReadBufferSizeSamples),
          raw_buffer(kMaxReadBufferSizeSamples) {}

    void Init() {
        reader_enabled = check_reader_enabled();
        data_collection_enabled = check_data_collection_enabled();
        {
            ::std::unique_lock<::std::mutex> lk(thread_state_mutex);
            switch (thread_state) {
                case ThreadState::kStateNotStarted:
                case ThreadState::kStateStopped:
                    thread_state = ThreadState::kStateNotStarted;
                    break;

                case ThreadState::kStateStarting:
                case ThreadState::kStateRunning:
                case ThreadState::kStateStopping:
                default:
                    // This means that Init was called multiple times before Close
                    // had finished.
                    ALOGE("Invalid thread state!");
                    return;
            }
        }
    }

    void FlushAsrRefBuffers() {
        // Flush ASR and REF buffers to prevent reading stale historical data
        // This is called when applications open interleaved streams
        ::std::unique_lock<::std::mutex> lk(read_mutex);
        asr_buffer.Clear();
        ref_buffer.Clear();
        ALOGI("Flushed ASR and REF buffers for new stream session");
    }

    void Close() {
        {
            ::std::unique_lock<::std::mutex> lk(thread_state_mutex);
            switch (thread_state) {
                case ThreadState::kStateStarting:
                case ThreadState::kStateRunning:
                    thread_state = ThreadState::kStateStopping;
                    break;

                case ThreadState::kStateNotStarted:
                case ThreadState::kStateStopping:
                case ThreadState::kStateStopped:
                default:
                    return;
            }
        }

        read_thread_should_exit.store(true);

        if (read_thread.joinable()) read_thread.join();

        {
            ::std::unique_lock<::std::mutex> lk(thread_state_mutex);
            thread_state = ThreadState::kStateStopped;
        }
    }

    void SetVoipState(bool on) {
        voip_enabled = on;
        if (processor) {
            processor->Set(kVoipState, on);
        }
    }

    void ResetFakeSamples() {
        old_time_point = ::std::chrono::steady_clock::now();
        samples_available_ns = ::std::chrono::nanoseconds::zero();

        ::std::unique_lock<::std::mutex> lk(read_mutex);
        asr_buffer.Clear();
        ref_buffer.Clear();
        voice_comm_buffer.Clear();
        raw_buffer.Clear();
    }

    void AddFakeSamples() {
        auto now = ::std::chrono::steady_clock::now();
        // delta contains the duration since this method was last called.
        // old_time_point gets reset each time we have real samples.
        auto delta = now - old_time_point;
        old_time_point = now;

        // Add the amount of time since we were last scheduled.
        // We accumuate the time to avoid gaps due to the rounding we do later.
        samples_available_ns += delta;
        // Cap the samples to a reasonable value.
        if (samples_available_ns > kMaxSampleCountMs) {
            // The conversion from ms to ns is handled by chrono.
            samples_available_ns = kMaxSampleCountMs;
        }

        // Figure out how many ms of audio we have accumulated.
        ::std::chrono::milliseconds available_ms =
            ::std::chrono::duration_cast<::std::chrono::milliseconds>(samples_available_ns);
        // Figure out the corresponding sample count.
        size_t sample_count = available_ms.count() * kSamplingRate / 1000;
        // Cap the sample count.
        sample_count = ::std::min(sample_count, kMaxReadBufferSizeSamples);
        // Subtract the consumed samples from the cumulative sample count.
        samples_available_ns -= ::std::chrono::milliseconds(sample_count * 1000 / kSamplingRate);

        // Copy as many fake samples as we have and determine if notification is needed
        bool should_notify = false;
        {
            ::std::unique_lock<::std::mutex> lk(read_mutex);
            asr_buffer.Push(fake_samples.data(), sample_count);
            ref_buffer.Push(fake_samples.data(), sample_count);
            voice_comm_buffer.Push(fake_samples.data(), sample_count);
            raw_buffer.Push(fake_samples.data(), sample_count);

            // Check if both ASR and REF buffers have at least the minimum required data
            // This ensures that interleaved streams can get 20ms of synchronized data
            size_t asr_size = asr_buffer.size();
            size_t ref_size = ref_buffer.size();

            if (asr_size != ref_size) {
                ALOGE("ASR and REF buffer size mismatch in AddFakeSamples: ASR=%zu, REF=%zu"
                      " - Flushing buffers to resync", asr_size, ref_size);
                // Flush buffers to resync and prevent passing garbage/misaligned data
                asr_buffer.Clear();
                ref_buffer.Clear();
                should_notify = false; // No data available after flush
            } else {
                should_notify = asr_size >= kMinDataAvailableSampleCount;
            }
        }

        if (should_notify) {
            data_available_cv.notify_all();
        }
    }

    bool GetSamplesValid() const { return samples_valid; }

    size_t ReadVoiceCommSamples(size_t max_sample_count, int16_t* samples) {
        if (!read_thread_running.load(::std::memory_order_relaxed)) {
            // Only start the thread after we start getting requests for samples.
            StartThread();
        }

        // Copy as many voice comm samples as we have.
        ::std::unique_lock<::std::mutex> lk(read_mutex);
        return voice_comm_buffer.Pop(samples, max_sample_count);
    }

    size_t ReadRawSamples(size_t max_sample_count, int16_t* samples) {
        if (!read_thread_running.load(::std::memory_order_relaxed)) {
            // Only start the thread after we start getting requests for samples.
            StartThread();
        }

        // Copy as many raw samples as we have.
        ::std::unique_lock<::std::mutex> lk(read_mutex);
        return raw_buffer.Pop(samples, max_sample_count);
    }

    size_t ReadInterleavedAsrRefSamples(size_t max_sample_count, int16_t* interleaved_samples) {
        if (!read_thread_running.load(::std::memory_order_relaxed)) {
            StartThread();
        }

        // Calculate samples per channel from total sample count (stereo = 2 channels)
        size_t max_sample_count_per_channel = max_sample_count / 2;

        // Temporary buffers for ASR and REF data
        std::vector<int16_t> asr_temp(max_sample_count_per_channel);
        std::vector<int16_t> ref_temp(max_sample_count_per_channel);

        size_t samples_read_per_channel = 0;
        {
            ::std::unique_lock<::std::mutex> lk(read_mutex);

            // Read the minimum available samples from both buffers to ensure synchronization
            size_t asr_available = asr_buffer.size();
            size_t ref_available = ref_buffer.size();
            size_t min_available = std::min(asr_available, ref_available);
            size_t samples_to_read = std::min(max_sample_count_per_channel, min_available);

            if (samples_to_read > 0) {
                // Read the same amount from both buffers
                size_t asr_read = asr_buffer.Pop(asr_temp.data(), samples_to_read);
                size_t ref_read = ref_buffer.Pop(ref_temp.data(), samples_to_read);

                // Log frame drop if buffers are out of sync
                if (asr_read != ref_read) {
                    ALOGW("Frame drop detected in interleaved read: ASR=%zu, REF=%zu samples",
                          asr_read, ref_read);
                }

                // Use the minimum of what was actually read (should be the same)
                samples_read_per_channel = std::min(asr_read, ref_read);

                // Interleave the samples: ASR on channel 0, REF on channel 1
                for (size_t i = 0; i < samples_read_per_channel; ++i) {
                    interleaved_samples[i * 2] = asr_temp[i];      // ASR channel (left)
                    interleaved_samples[i * 2 + 1] = ref_temp[i]; // REF channel (right)
                }
            }
        }

        // Return total samples read (samples_per_channel * 2 channels)
        return samples_read_per_channel * 2;
    }

    bool read_thread_done() const {
        return read_thread_should_exit.load(::std::memory_order_relaxed);
    }

    void StartThread() {
        {
            ::std::unique_lock<::std::mutex> lk(thread_state_mutex);
            switch (thread_state) {
                case ThreadState::kStateNotStarted:
                    thread_state = ThreadState::kStateStarting;
                    break;

                case ThreadState::kStateStarting:
                case ThreadState::kStateRunning:
                case ThreadState::kStateStopping:
                case ThreadState::kStateStopped:
                default:
                    return;
            }
        }

        read_thread_running.store(false);

        read_thread = ::std::thread(&AudioStream::Impl::ReadThreadRun, this);
    }

    // Read thread entry point.
    void ReadThreadRun() {
        read_thread_should_exit.store(false);
        read_thread_running.store(true);

        // Use nice value -19 (like AudioFlinger) for audio processing thread priority
        androidSetThreadPriority(0, ANDROID_PRIORITY_URGENT_AUDIO);
        ALOGI("Set audio processing thread priority to ANDROID_PRIORITY_URGENT_AUDIO");

        // set up audio config and reader with specific ffm type and use case.
        std::vector<FfAudioConfig> in_config;
        std::vector<FfAudioConfig> out_config;

        generate_audio_config(in_config, out_config);

        ::std::vector<CircularBuffer<int16_t>*> circular_buffers;
        for (size_t i = 0; i < out_config.size(); ++i) {
            if (!out_config[i].name.compare("asr")) {
                circular_buffers.push_back(&asr_buffer);
                continue;
            }
            if (!out_config[i].name.compare("sww")) {
                circular_buffers.push_back(&ref_buffer);
                continue;
            }
            if (!out_config[i].name.compare("voice_comm")) {
                circular_buffers.push_back(&voice_comm_buffer);
                continue;
            }
            if (!out_config[i].name.compare("raw")) {
                circular_buffers.push_back(&raw_buffer);
                continue;
            }
        }

        // set up buffers for audio streams
        ::std::vector<::std::vector<int8_t>> in_buffers(in_config.size());
        for (int i = 0; i < in_config.size(); i++) {
            size_t bytes = audio_bytes_per_frame(in_config[i].channel_count, in_config[i].format) *
                           in_config[i].sample_rate * kPeriodSizeMs.count() / 1000;
            in_buffers[i].resize(bytes, 0);
        }

        ::std::vector<std::vector<int16_t>> out_buffers(out_config.size());
        for (int i = 0; i < out_config.size(); i++) {
            size_t samples = out_config[i].channel_count * out_config[i].sample_rate *
                             kPeriodSizeMs.count() / 1000;
            out_buffers[i].resize(samples, 0);
        }

        // Alsa reader is used for both dsp and dsp-less solution.
        std::unique_ptr<AudioReader> reader = AudioReader::Create(AudioReader::kReaderTypeAlsa);
        int card_id = -1;
        int device_id = -1;
        get_alsa_card_device_id(&card_id, &device_id);
        reader->Set(kAlsaCardId, card_id);
        reader->Set(kAlsaDeviceId, device_id);
        reader->Set(kPeriodCount, kReaderPeriodCount);

        bool disconnect_reported = false;

        if (get_ffm_type() == kDspless) {
            // FIXME: mic channel count and ref channel count needs to be
            // configured for each product.
            reader->Set(kRefChannelCount, kRefCount);
            reader->Set(kMicChannelCount, kMicCount);
            processor = AudioProcessor::Create(AudioProcessor::kProcessorTypeDspless);
        } else {
            processor = AudioProcessor::Create(AudioProcessor::kProcessorTypeDsp);
        }

        int mode = kNormalMode;
        if (data_collection_enabled) {
            mode = kDataCollectionMode;
        }

        bool processor_opened = processor->Open(in_config, out_config, kPeriodSizeMs.count(), mode);

        ALOGI("read thread started!");

        ResetFakeSamples();
        // start processor
        while (!read_thread_done()) {
            while (!reader_opened && !read_thread_done()) {
                // Try to open the reader only if it is enabled.
                if (reader_enabled) {
                    if (reader->Open(in_config, kPeriodSizeMs.count())) {
                        reader_opened = true;
                        ALOGI("read thread: reader device open.");
                        disconnect_reported = false;
                        processor->Set(kVoipState, voip_enabled);
                        break;
                    }

                    if (!disconnect_reported) {
                        ALOGW("cannot open reader!");
                        disconnect_reported = true;
                    }
                }
                samples_valid = false;

                // Keep adding fake samples until it is time to check if USB is up.
                for (int i = 0; i < kMicCheckIntervalMs / kReadBufferSizeMs; ++i) {
                    AddFakeSamples();
                    ::std::this_thread::sleep_for(::std::chrono::milliseconds(kReadBufferSizeMs));
                }
            }

            if (read_thread_done()) break;

            // Read mic and ref with a length corresponding to the period size specified on Open.
            if (reader->Read(in_buffers) < 0) {
                reader->Close();
                ALOGI("read thread: reader device close.");
                reader_opened = false;
                // If device is closed or there is an error, we need to provide fake
                // samples. Reset the state of the fake samples so that we present the
                // correct number of samples to the readers.
                ResetFakeSamples();
                continue;
            }

            samples_valid = true;

            if (read_thread_done()) break;

            // Process one period size of data.
            if (!processor_opened) {
                processor_opened =
                    processor->Open(in_config, out_config, kPeriodSizeMs.count(), mode);
            }
            if (processor_opened) processor->Process(in_buffers, out_buffers);

            // Push data to output stream buffers and determine if notification is needed
            bool should_notify = false;
            {
                ::std::unique_lock<::std::mutex> lk(read_mutex);
                for (size_t i = 0; i < out_config.size(); ++i) {
                    circular_buffers[i]->Push(out_buffers[i].data(), out_buffers[i].size());
                }

                // Check if both ASR and REF buffers have at least the minimum required data
                // This ensures that interleaved streams can get 20ms of synchronized data
                size_t asr_size = asr_buffer.size();
                size_t ref_size = ref_buffer.size();

                if (asr_size != ref_size) {
                    ALOGE("ASR and REF buffer size mismatch: ASR=%zu, REF=%zu"
                          " - Flushing buffers to resync", asr_size, ref_size);
                    // Flush buffers to resync and prevent passing garbage/misaligned data
                    asr_buffer.Clear();
                    ref_buffer.Clear();
                    should_notify = false; // No data available after flush
                } else {
                    should_notify = asr_size >= kMinDataAvailableSampleCount;
                }
            }

            if (should_notify) {
                data_available_cv.notify_all();
            }
        }

        read_thread_running.store(false);

        ALOGI("Read thread done.");
    }

    enum class ThreadState {
        kStateNotStarted,
        kStateStarting,
        kStateRunning,
        kStateStopping,
        kStateStopped
    };

    ThreadState thread_state{ThreadState::kStateNotStarted};

    bool samples_valid{false};
    CircularBuffer<int16_t> asr_buffer;
    CircularBuffer<int16_t> ref_buffer;
    CircularBuffer<int16_t> voice_comm_buffer;
    CircularBuffer<int16_t> raw_buffer;
    ::std::array<int16_t, kMaxReadBufferSizeSamples> fake_samples{{0}};

    ::std::atomic<bool> read_thread_should_exit{false};
    ::std::atomic<bool> read_thread_running{false};

    ::std::thread read_thread;

    // Protects asr/ref/voip/raw buffer.
    ::std::mutex read_mutex;
    // Protects the thread state.
    ::std::mutex thread_state_mutex;
    // Condition variable for notifying when minimum required data is available
    ::std::condition_variable data_available_cv;
    // Mutex for the condition variable
    ::std::mutex cv_mutex;

    // keeps track of fake samples needed when the USB interface is not up yet.
    ::std::chrono::nanoseconds samples_available_ns{0};
    ::std::chrono::steady_clock::time_point old_time_point{
        ::std::chrono::steady_clock::time_point::min()};

    std::unique_ptr<AudioProcessor> processor;
    bool reader_opened{false};
    bool reader_enabled{true};

    bool data_collection_enabled{false};
    bool voip_enabled{false};
};

AudioStream::AudioStream() { impl_.reset(new Impl()); }

AudioStream::~AudioStream() { Close(); }

void AudioStream::Start() { impl_->Init(); }

void AudioStream::Close() { impl_->Close(); }

bool AudioStream::GetSamplesValid() const { return impl_->GetSamplesValid(); }

size_t AudioStream::ReadVoiceCommSamples(size_t max_sample_count, int16_t* samples) {
    return impl_->ReadVoiceCommSamples(max_sample_count, samples);
}

size_t AudioStream::ReadRawSamples(size_t max_sample_count, int16_t* samples) {
    return impl_->ReadRawSamples(max_sample_count, samples);
}

size_t AudioStream::ReadInterleavedAsrRefSamples(size_t max_sample_count,
                                                 int16_t* interleaved_samples) {
    return impl_->ReadInterleavedAsrRefSamples(max_sample_count, interleaved_samples);
}

size_t AudioStream::GetReadBufferSizeFrames() const {
    return kReadBufferSizeMs.count() * kSamplingRate / 1000;
}

size_t AudioStream::GetSamplingRate() const { return kSamplingRate; }

void AudioStream::SetVoipState(bool on) { impl_->SetVoipState(on); }

bool AudioStream::WaitForDataAvailable(const std::chrono::milliseconds timeout) {
    std::unique_lock<std::mutex> cv_lock(impl_->cv_mutex);
    return impl_->data_available_cv.wait_for(cv_lock, timeout) == std::cv_status::no_timeout;
}

void AudioStream::FlushAsrRefBuffers() { impl_->FlushAsrRefBuffers(); }

}  // namespace farfield
