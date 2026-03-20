/*
 * Copyright (c) 2023 - 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "audio_source_interface.h"

#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <chrono>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include <android-base/macros.h>
#include <cutils/properties.h>
#include <hardware/audio.h>
#include <system/audio.h>
#include <tinyalsa/asoundlib.h>

#include "audio_stream.h"
#include "ff_common_defs.h"
#include "misc_utils.h"

#undef LOG_TAG
#define LOG_TAG "mic_stream"

//#define VERBOSE_STATS

namespace farfield {
namespace {

// This value determines how long we are willing to wait for samples to
// be available.  This value is emperical and can be tuned if side effects
// are present.
constexpr int kMaxSampleReadRetries = 2;

// Voice wakeup mixer control values
constexpr int kVoiceWakeupEnabled = 3;
constexpr int kVoiceWakeupDisabled = 0;
// Seamless mode enables continuous audio data capture while waking up by voice
constexpr int kSeamlessModeEnabled = 1;

static AudioStream* g_audio_stream = nullptr;

uint32_t in_get_sample_rate(const struct audio_stream* stream) {
    UNUSED(stream);
    return g_audio_stream->GetSamplingRate();
}

int in_set_sample_rate(struct audio_stream* stream, uint32_t rate) {
    UNUSED(stream);
    UNUSED(rate);
    return 0;
}

size_t in_get_buffer_size(const struct audio_stream* stream) {
    UNUSED(stream);
    return g_audio_stream->GetReadBufferSizeFrames() * sizeof(int16_t);
}

audio_channel_mask_t in_get_channels(const struct audio_stream* stream) {
    UNUSED(stream);
    return AUDIO_CHANNEL_IN_MONO;
}

audio_format_t in_get_format(const struct audio_stream* stream) {
    UNUSED(stream);
    return AUDIO_FORMAT_PCM_16_BIT;
}

int in_set_format(struct audio_stream* stream, audio_format_t format) {
    UNUSED(stream);
    UNUSED(format);
    return 0;
}

int in_standby(struct audio_stream* stream) {
    UNUSED(stream);
    return 0;
}

int in_dump(const struct audio_stream* stream, int fd) {
    UNUSED(stream);
    UNUSED(fd);
    return 0;
}

int in_set_parameters(struct audio_stream* stream, const char* kvpairs) {
    UNUSED(stream);
    UNUSED(kvpairs);
    return 0;
}

char* in_get_parameters(const struct audio_stream* stream, const char* keys) {
    UNUSED(stream);
    if (strcmp(keys, "FastCaptureDefeat") == 0) {
        /* Not support fast capture,as the result return true here */
        return strdup("true");
    }
    return strdup("");
}

int in_add_audio_effect(const struct audio_stream* stream, effect_handle_t effect) {
    UNUSED(stream);
    UNUSED(effect);
    return 0;
}

int in_remove_audio_effect(const struct audio_stream* stream, effect_handle_t effect) {
    UNUSED(stream);
    UNUSED(effect);
    return 0;
}

int in_set_gain(struct audio_stream_in* stream, float gain) {
    UNUSED(stream);
    UNUSED(gain);
    return 0;
}

uint32_t in_get_input_frames_lost(struct audio_stream_in* stream) {
    UNUSED(stream);
    return 0;
}

ssize_t in_read(
    StreamId stream_id,
    ::std::function<size_t(AudioStream& dsp_audio, size_t max_sample_count, int16_t* samples)>
        read_samples,
    struct audio_stream_in* stream, void* buffer, size_t bytes) {
    UNUSED(stream);

    // Make sure this is not accessed after the dsp_audio object has been
    // destroyed.
    if (!g_audio_stream) {
        return -1;
    }

    if (!buffer || !bytes || !read_samples) return -1;

    // If the audio format changes, sample_count may need to be calculated
    // differently.
    size_t sample_count = bytes / sizeof(int16_t);
    size_t samples_read = 0;
    size_t samples_to_read = sample_count;
    int16_t* samples_buffer = reinterpret_cast<int16_t*>(buffer);

    int count = 0;

    // While we are not done reading samples, keep retrying.
    while (count++ < kMaxSampleReadRetries) {
        auto result = read_samples(*g_audio_stream, samples_to_read, samples_buffer);
        samples_read += result;
        samples_buffer += result;
        samples_to_read -= result;

        // If we have enough samples or have read at least the minimum required amount, return immediately
        if (!samples_to_read || samples_read >= kMinDataAvailableSampleCount) break;

        // Wait for data to be available with a timeout that accounts for system scheduling delays.
        auto wait_result = g_audio_stream->WaitForDataAvailable(kWaitTimeoutMs);
        if (!wait_result) {
            ALOGW("Timeout waiting for audio data.");
        }
    }

#ifdef VERBOSE_STATS
    {
        static auto old_now = ::std::chrono::steady_clock::now();
        static int count = 0;
        static size_t total_sample_count = 0;

        auto now = ::std::chrono::steady_clock::now();

        if (count == 0) {
            old_now = now;
        }

        total_sample_count += samples_read;

        if (++count % 200 == 0) {
            auto delta_ms =
                ::std::chrono::duration_cast<::std::chrono::milliseconds>(now - old_now).count();
            old_now = now;

            // Avoid div0.
            if (!delta_ms) ++delta_ms;
            ALOGI("%s_in_read %d : %llu(ms) -- %u %ssamples, %llu samples/s",
                  kStreamName[stream_id], count, delta_ms, total_sample_count,
                  g_audio_stream->GetSamplesValid() ? "" : "fake ",
                  total_sample_count * 1000 / delta_ms);
            total_sample_count = 0;
        }
    }
#endif

    //  ALOGI("framesRead: %d", samples_read);

    return samples_read * sizeof(int16_t);
}

ssize_t voice_comm_in_read(struct audio_stream_in* stream, void* buffer, size_t bytes) {
    return in_read(kVoiceStreamId, &AudioStream::ReadVoiceCommSamples, stream, buffer, bytes);
}

ssize_t raw_in_read(struct audio_stream_in* stream, void* buffer, size_t bytes) {
    return in_read(kRawMicStreamId, &AudioStream::ReadRawSamples, stream, buffer, bytes);
}

ssize_t interleaved_asr_ref_in_read(struct audio_stream_in* stream, void* buffer, size_t bytes) {
    return in_read(kInterleavedAsrRefStreamId, &AudioStream::ReadInterleavedAsrRefSamples,
                   stream, buffer, bytes);
}
}

class AudioSource : public AudioSourceInterface {
   public:
    AudioSource();

    ~AudioSource() override;

    bool OpenVoiceComm(struct audio_stream_in* stream_in) override;

    bool OpenRaw(struct audio_stream_in* stream_in) override;

    bool OpenInterleavedAsrRef(struct audio_stream_in* stream_in) override;

    void CloseVoiceComm() override;

    void CloseRaw() override;

    void CloseInterleavedAsrRef() override;

    void SetVoipState(bool on) override;

    bool IsVoiceWakeupSupported() override;

    bool SetVoiceWakeupEnabled(bool enabled) override;

    static AudioSource* Instance();

   private:
    void InitializeSeamlessMode();
    bool OpenStreamCommon(struct audio_stream_in* stream_in);

    AudioStream audio_stream_;

    static std::unique_ptr<AudioSource> sInstance;
    static std::mutex sSingletonMutex;  // protects sInstance
};

AudioSource::AudioSource() {
    // create audio_stream processor
    g_audio_stream = &audio_stream_;
    audio_stream_.Start();

    // Initialize Seamless Mode once during startup
    InitializeSeamlessMode();
}

AudioSource::~AudioSource() {
    audio_stream_.Close();
    g_audio_stream = nullptr;
}

bool AudioSource::OpenVoiceComm(struct audio_stream_in* stream_in) {
    if (!OpenStreamCommon(stream_in)) return false;
    stream_in->read = voice_comm_in_read;
    return true;
}

bool AudioSource::OpenRaw(struct audio_stream_in* stream_in) {
    if (!OpenStreamCommon(stream_in)) return false;
    stream_in->read = raw_in_read;
    return true;
}

bool AudioSource::OpenInterleavedAsrRef(struct audio_stream_in* stream_in) {
    if (!OpenStreamCommon(stream_in)) return false;

    // Flush ASR and REF buffers to prevent reading stale historical data
    audio_stream_.FlushAsrRefBuffers();

    // Override channel configuration for stereo output
    stream_in->common.get_channels = [](const struct audio_stream* stream) -> audio_channel_mask_t {
        UNUSED(stream);
        return AUDIO_CHANNEL_IN_STEREO;
    };

    stream_in->read = interleaved_asr_ref_in_read;
    return true;
}

void AudioSource::CloseVoiceComm() {
    // TODO: Implement
}

void AudioSource::CloseRaw() {
    // TODO: Implement
}

void AudioSource::CloseInterleavedAsrRef() {
    // TODO: Implement
}

void AudioSource::SetVoipState(bool on) { g_audio_stream->SetVoipState(on); }

bool AudioSource::IsVoiceWakeupSupported() {
    // For now, assume voice wakeup is always supported
    // This could be enhanced to check actual hardware capabilities
    return true;
}

bool AudioSource::SetVoiceWakeupEnabled(bool enabled) {
    // Check if voice wakeup is supported first
    if (!IsVoiceWakeupSupported()) {
        ALOGE("Voice wakeup is not supported on this device");
        return false;
    }

    // Use mixer API to control voice wakeup
    struct mixer* mixer = nullptr;
    struct mixer_ctl* ctl = nullptr;
    int ret = 0;

    // Open the mixer for the voice SDK card
    mixer = mixer_open(kVoiceSdkCardId);
    if (!mixer) {
        ALOGE("Failed to open mixer for card %zu", kVoiceSdkCardId);
        return false;
    }

    // Set 'Voice WakeUp Switch' to enable (3) or disable (0)
    ctl = mixer_get_ctl_by_name(mixer, "Voice WakeUp Switch");
    if (!ctl) {
        ALOGE("Failed to get 'Voice WakeUp Switch' control");
        mixer_close(mixer);
        return false;
    }

    ret = mixer_ctl_set_value(ctl, 0, enabled ? kVoiceWakeupEnabled : kVoiceWakeupDisabled);
    if (ret < 0) {
        ALOGE("Failed to set Voice WakeUp Switch to %d: %d",
              enabled ? kVoiceWakeupEnabled : kVoiceWakeupDisabled, ret);
        mixer_close(mixer);
        return false;
    }

    ALOGI("Voice wakeup %s successfully", enabled ? "enabled" : "disabled");

    mixer_close(mixer);
    return true;
}

void AudioSource::InitializeSeamlessMode() {
    struct mixer* mixer = mixer_open(kVoiceSdkCardId);
    if (!mixer) {
        ALOGE("Failed to open mixer for Seamless Mode initialization");
        return;
    }

    struct mixer_ctl* ctl = mixer_get_ctl_by_name(mixer, "Seamless Mode");
    if (!ctl) {
        ALOGE("Failed to get 'Seamless Mode' control during initialization");
        mixer_close(mixer);
        return;
    }

    int ret = mixer_ctl_set_value(ctl, 0, kSeamlessModeEnabled);
    if (ret < 0) {
        ALOGE("Failed to initialize Seamless Mode: %d", ret);
        return;
    }

    ALOGI("Seamless Mode initialized successfully");
    mixer_close(mixer);
}

bool AudioSource::OpenStreamCommon(struct audio_stream_in* stream_in) {
    if (!stream_in) return false;

    stream_in->common.get_sample_rate = in_get_sample_rate;
    stream_in->common.set_sample_rate = in_set_sample_rate;
    stream_in->common.get_buffer_size = in_get_buffer_size;
    stream_in->common.get_channels = in_get_channels;
    stream_in->common.get_format = in_get_format;
    stream_in->common.set_format = in_set_format;
    stream_in->common.standby = in_standby;
    stream_in->common.dump = in_dump;
    stream_in->common.set_parameters = in_set_parameters;
    stream_in->common.get_parameters = in_get_parameters;
    stream_in->common.add_audio_effect = in_add_audio_effect;
    stream_in->common.remove_audio_effect = in_remove_audio_effect;
    stream_in->set_gain = in_set_gain;
    stream_in->get_input_frames_lost = in_get_input_frames_lost;

    return true;
}

std::unique_ptr<AudioSource> AudioSource::sInstance = nullptr;
std::mutex AudioSource::sSingletonMutex;

AudioSource* AudioSource::Instance() {
    std::lock_guard<std::mutex> l(sSingletonMutex);

    if (!sInstance) {
        // This object is only destroyed when the process exits.
        sInstance = ::std::make_unique<AudioSource>();
    }
    return sInstance.get();
}

AudioSourceInterface* AudioSourceInterface::GetInstance() { return AudioSource::Instance(); }
}  // namespace farfield
