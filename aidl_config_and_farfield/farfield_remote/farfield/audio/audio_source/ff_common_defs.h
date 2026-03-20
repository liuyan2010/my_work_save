/*
 * Copyright (c) 2023 - 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#include <string>
#include <sstream>
#include <vector>
#include <system/audio.h>

namespace farfield {

constexpr size_t kSamplingRate = 16000;

constexpr size_t kInputChannelCount = 4;
constexpr ::std::chrono::milliseconds kReadBufferSizeMs(25);

// Time interval to check if reader is ready.
constexpr ::std::chrono::milliseconds kMicCheckIntervalMs(1000);

// This is the maximum number of samples between two consecutive read calls.
// It is used as a sanity check.
constexpr ::std::chrono::milliseconds kMaxSampleCountMs(100);  // 100 ms.

constexpr size_t kMaxReadBufferSizeSamples =
    kSamplingRate * kInputChannelCount * kReadBufferSizeMs.count() / 1000;

// Minimum sample count threshold for data availability notifications
constexpr ::std::chrono::milliseconds kMinDataAvailableSampleCountMs(20);  // 20 ms.
constexpr size_t kMinDataAvailableSampleCount =
    kSamplingRate * kMinDataAvailableSampleCountMs.count() / 1000;

// Timeout for waiting for audio data availability
// The timeout (100ms) is chosen to be larger than the minimum data threshold (20ms) because:
// - CPU scheduling and system load can delay the 20ms data from being ready exactly on time
// - 100ms provides reasonable margin for scheduling jitter
// - It's still short enough to maintain acceptable latency
constexpr ::std::chrono::milliseconds kWaitTimeoutMs(100);

// Circular buffer size for 5 seconds of audio data
// When exiting OWL mode, there could be more than 2s of history audio data that needs to be preserved,
// so we need a larger buffer to ensure no audio data is lost during mode transitions.
constexpr ::std::chrono::milliseconds kCircularBufferSizeMs(5000);
constexpr size_t kCircularBufferSizeSamples = kSamplingRate * kCircularBufferSizeMs.count() / 1000;

// Use bootmode to stop driver running in Diag mode.
constexpr char kBootModeFilePath[] = "/proc/idme/bootmode";
constexpr int kDiagMode = 2;

// 8570 sound card name
static const char kMt8570CardName[] = "sndvoicedspcard";
constexpr int kMaxAlsaCardId = 8;
constexpr int kMt8570DcDeviceId = 1;

// Virtual sound card id for reading mic and ref data through voice sdk.
constexpr size_t kVoiceSdkCardId = 86;
constexpr size_t kVoiceSdkDeviceId = 69;

constexpr uint32_t kFosFlagsAdbRoot = 0x00000002u;
constexpr const char kFosFlagsFilePath[] = "/proc/idme/fos_flags";
constexpr char kIdmeOemData[] = "/proc/idme/oem_data";

// FIXME: Mic/Ref channel count should be configured according to HW configuration.
constexpr size_t kMicCount = 2;
constexpr size_t kRefCount = 6;

enum FfStatus {
    kStatusOk,
    kStatusFailed,
};

enum FfmType { kMt8570, kDspless, kUnknownFfm };

struct FfAudioConfig {
    std::string ToString() const {
        std::stringstream ss;
        // clang-format off
            ss <<
              "format: " << format << " " <<
              "sample_depth: " << bit_depth  << " " <<
              "channel_count: " << channel_count  << " " <<
              "sample_rate: " << sample_rate << " " <<
              "period_size_ms: " << period_size_ms << " " <<
              "period_count: " << period_count;
        // clang-format on
        return ss.str();
    }

    std::string name;
    audio_format_t format;
    size_t bit_depth;
    size_t channel_count;
    size_t sample_rate;
    size_t period_size_ms;
    size_t period_count;
};

enum FfParameter {
    kAlsaCardId,
    kAlsaDeviceId,
    kPeriodCount,
    kMicChannelCount,
    kRefChannelCount,
    kRefSource,
    kProcessMode,
    kVoipState
};

enum AfeProcessingMode {
    kNormalMode,
    kDataCollectionMode,
};

// Warning: Do not renumber these without also changing kStreamName.
enum StreamId {
    kVoiceStreamId = 0,
    kRawMicStreamId = 1,
    kInterleavedAsrRefStreamId = 2,
    kMaxStreamId
};

const char* const kStreamName[3] = {"voice_comm", "raw", "interleaved_asr_ref"};

// Audio config
const ::std::vector<FfAudioConfig> kDataCollectionInConfig = {{.name = "mic",
                                                               .format = AUDIO_FORMAT_PCM_32_BIT,
                                                               .bit_depth = 32,
                                                               .channel_count = 4,
                                                               .sample_rate = 16000},
                                                              {.name = "ref",
                                                               .format = AUDIO_FORMAT_PCM_32_BIT,
                                                               .bit_depth = 32,
                                                               .channel_count = 3,
                                                               .sample_rate = 16000},
                                                              {.name = "asr",
                                                               .format = AUDIO_FORMAT_PCM_32_BIT,
                                                               .bit_depth = 32,
                                                               .channel_count = 1,
                                                               .sample_rate = 16000},
                                                              {.name = "sww",
                                                               .format = AUDIO_FORMAT_PCM_32_BIT,
                                                               .bit_depth = 32,
                                                               .channel_count = 1,
                                                               .sample_rate = 16000},
                                                              {.name = "voice_comm",
                                                               .format = AUDIO_FORMAT_PCM_32_BIT,
                                                               .bit_depth = 32,
                                                               .channel_count = 1,
                                                               .sample_rate = 16000}};

const ::std::vector<FfAudioConfig> kDataCollectionOutConfig = {{.name = "asr",
                                                                .format = AUDIO_FORMAT_PCM_16_BIT,
                                                                .bit_depth = 16,
                                                                .channel_count = 1,
                                                                .sample_rate = 16000},
                                                               {.name = "voice_comm",
                                                                .format = AUDIO_FORMAT_PCM_16_BIT,
                                                                .bit_depth = 16,
                                                                .channel_count = 1,
                                                                .sample_rate = 16000},
                                                               {.name = "sww",
                                                                .format = AUDIO_FORMAT_PCM_16_BIT,
                                                                .bit_depth = 16,
                                                                .channel_count = 1,
                                                                .sample_rate = 16000}};

const ::std::vector<FfAudioConfig> kDspNormalInConfig = {{.name = "asr",
                                                          .format = AUDIO_FORMAT_PCM_16_BIT,
                                                          .bit_depth = 16,
                                                          .channel_count = 1,
                                                          .sample_rate = 16000},
                                                         {.name = "sww",
                                                          .format = AUDIO_FORMAT_PCM_16_BIT,
                                                          .bit_depth = 16,
                                                          .channel_count = 1,
                                                          .sample_rate = 16000},
                                                         {.name = "ref_downmix",
                                                          .format = AUDIO_FORMAT_PCM_16_BIT,
                                                          .bit_depth = 16,
                                                          .channel_count = 1,
                                                          .sample_rate = 16000},
                                                         {.name = "raw",
                                                          .format = AUDIO_FORMAT_PCM_16_BIT,
                                                          .bit_depth = 16,
                                                          .channel_count = 1,
                                                          .sample_rate = 16000}};
/*
const std::vector<FfAudioConfig> kDsplessInConfig = {{.name = "mic",
                                                      .format = AUDIO_FORMAT_PCM_16_BIT,
                                                      .bit_depth = 16,
                                                      .channel_count = 4,
                                                      .sample_rate = 16000},
                                                     {.name = "ref",
                                                      .format = AUDIO_FORMAT_PCM_16_BIT,
                                                      .bit_depth = 16,
                                                      .channel_count = 6,
                                                      .sample_rate = 16000}};
*/
// ASP receives interleaved mic and ref as input and extracts ref before processing.
// FIXME: channel_count should be configured for each product.
const std::vector<FfAudioConfig> kDsplessInConfig = {{.name = "mic",
                                                      .format = AUDIO_FORMAT_PCM_16_BIT,
                                                      .bit_depth = 16,
                                                      .channel_count = kMicCount + kRefCount,
                                                      .sample_rate = 16000}};

const ::std::vector<FfAudioConfig> kNormalOutConfig = {{.name = "asr",
                                                        .format = AUDIO_FORMAT_PCM_16_BIT,
                                                        .bit_depth = 16,
                                                        .channel_count = 1,
                                                        .sample_rate = 16000},
                                                       {.name = "sww",
                                                        .format = AUDIO_FORMAT_PCM_16_BIT,
                                                        .bit_depth = 16,
                                                        .channel_count = 1,
                                                        .sample_rate = 16000},
                                                       {.name = "voice_comm",
                                                        .format = AUDIO_FORMAT_PCM_16_BIT,
                                                        .bit_depth = 16,
                                                        .channel_count = 1,
                                                        .sample_rate = 16000},
                                                       {.name = "raw",
                                                        .format = AUDIO_FORMAT_PCM_16_BIT,
                                                        .bit_depth = 16,
                                                        .channel_count = 1,
                                                        .sample_rate = 16000}};

}  // namespace farfield
