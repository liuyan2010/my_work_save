/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "alsa_reader.h"

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <chrono>
#include <thread>
#include <fstream>

#include <cutils/properties.h>
#include <system/audio.h>

#include "misc_utils.h"

#undef LOG_TAG
#define LOG_TAG "audio_reader"

namespace farfield {
namespace {

pcm_format audio_format_to_pcm_format(const audio_format_t format) {
    switch (format) {
        case AUDIO_FORMAT_PCM_16_BIT:
            return PCM_FORMAT_S16_LE;
        case AUDIO_FORMAT_PCM_24_BIT_PACKED:
            return PCM_FORMAT_S24_3LE;
        case AUDIO_FORMAT_PCM_8_24_BIT:
            return PCM_FORMAT_S24_LE;
        case AUDIO_FORMAT_PCM_32_BIT:
            return PCM_FORMAT_S32_LE;
        default:
            ALOGE("invalid pcm format %#x", format);
            return PCM_FORMAT_S16_LE;
    }
}

#ifdef ENABLE_DEBUG_MODE
bool check_debug_mode_enabled() {
    if (property_get_bool("persist.vendor.ff.debug.enable", 0)
#ifndef ENABLE_AUDIO_CAPTURE
        && (idme_get_fos_flags() & kFosFlagsAdbRoot)
#endif
            ) {
        ALOGI("Far-Field Reader Debug Mode Enabled");
        return true;
    }
    ALOGI("Far-Field Reader Debug Mode Disabled");
    return false;
}
#endif  // ENABLE_DEBUG_MODE
}

AlsaReader::~AlsaReader() { Close(); }

bool AlsaReader::Open(const std::vector<FfAudioConfig>& audio_config, size_t period_size_ms) {
    if (in_pcm_) Close();

    if (!audio_config.size()) {
        ALOGE("audio_config cannot be empty!");
        return false;
    }

    audio_config_ = audio_config;

    channel_count_ = 0;
    bytes_per_frame_.resize(0);
    for (size_t i = 0; i < audio_config.size(); ++i) {
        auto& c = audio_config[i];
#ifdef ENABLE_DEBUG_MODE
        if (c.name == "raw") raw_stream_index_ = channel_count_;
#endif
        channel_count_ += c.channel_count;
        bytes_per_frame_.push_back(audio_bytes_per_frame(c.channel_count, c.format));
    }

    struct pcm_config config;
    ::std::memset(&config, 0, sizeof(config));

    config.channels = channel_count_;
    config.period_count = period_count_;
    // The sample rate, format of streams reading from one alsa node must be the same.
    config.rate = audio_config[0].sample_rate;
    config.format = audio_format_to_pcm_format(audio_config[0].format);
    config.period_size = config.rate * period_size_ms / 1000;

    in_pcm_ = pcm_open(card_id_, device_id_, PCM_IN, &config);
    if (!in_pcm_) {
        ALOGE(
            "cannot open card: %d, device: %d, expecting %d channels in "
            "format: %d, sample_rate %d",
            card_id_, device_id_, config.channels, config.format, config.rate);
        return false;
    }

    if (!pcm_is_ready(in_pcm_) || pcm_start(in_pcm_)) {
        ALOGE(
            "cannot open card (%s): %d, device: %d, expecting %d channels in "
            "format: %d",
            pcm_get_error(in_pcm_), card_id_, device_id_, config.channels, config.format);
        Close();
        return false;
    }

    ALOGI("pcm open.");

    // Pre-allocate buffer for reading data with a length of one period.
    bytes_per_interleaved_frame_ = audio_bytes_per_frame(channel_count_, audio_config_[0].format);
    frame_size_ = audio_config[0].sample_rate * period_size_ms / 1000;
    interleaved_data_ = ::std::vector<int8_t>(frame_size_ * bytes_per_interleaved_frame_, 0);

#ifdef ENABLE_DEBUG_MODE
    debug_mode_enabled_ = check_debug_mode_enabled();
    if (debug_mode_enabled_) {
        // Enable DSP debug mode through IPC.
        int debug_mode = 1;
        int rc =
            client_.aas_command(NULL, ASP_CMD_SET_DSP_OVERWRITE_MIC0, sizeof(int), &debug_mode, 0, NULL);
        if (rc) {
            ALOGE("%s: Failed to set dsp debug mode. error %d", __FUNCTION__, rc);
        }
        next_debug_sample_ = -1;
    }
#endif  // ENABLE_DEBUG_MODE

    return true;
}

FfStatus AlsaReader::Set(uint32_t key, int value) {
    switch (key) {
        case kAlsaCardId:
            if (in_pcm_) {
                ALOGE("Card id cannot be set while pcm node is open.");
                return kStatusFailed;
            }
            card_id_ = value;
            ALOGI("Set ALSA card id %d\n", card_id_);
            break;
        case kAlsaDeviceId:
            if (in_pcm_) {
                ALOGE("Device id cannot be set while pcm node is open.");
                return kStatusFailed;
            }
            device_id_ = value;
            ALOGI("Set ALAS device id %d\n", device_id_);
            break;
        case kPeriodCount:
            if (in_pcm_) {
                ALOGE("Period count cannot be set while pcm node is open.");
                return kStatusFailed;
            }
            period_count_ = value;
            ALOGI("Set period count: %d\n", period_count_);
            break;
        case kMicChannelCount: {
            struct mixer* mixer = mixer_open(card_id_);
            if (!mixer) {
                ALOGE("Cannot open mixer for sound card %d", card_id_);
                return kStatusFailed;
            }
            mixer_ctl_set_value(mixer_get_ctl_by_name(mixer, "Voicesdk merged mic channel"), 0, value);
            mixer_close(mixer);
            ALOGI("Set mic channel count %d\n", value);
            break;
        }
        case kRefChannelCount: {
            struct mixer* mixer = mixer_open(card_id_);
            if (!mixer) {
                ALOGE("Cannot open mixer for sound card %d", card_id_);
                return kStatusFailed;
            }
            mixer_ctl_set_value(mixer_get_ctl_by_name(mixer, "Voicesdk merged ref channel"), 0, value);
            mixer_close(mixer);
            ALOGI("Set reference channel count %d\n", value);
            break;
        }
        case kRefSource: {
            // FIXME: The control should use the same sound card of this reader.
            int card_id = 2;
            struct mixer* mixer = mixer_open(card_id);
            if (!mixer) {
                ALOGE("Cannot open mixer for sound card %d", card_id);
                return kStatusFailed;
            }
            mixer_ctl_set_value(mixer_get_ctl_by_name(mixer, "PCM Capture Source"), 0, value);
            ALOGI("Set loopback source %d\n", value);
            mixer_close(mixer);
            break;
        }
        default:
            ALOGW("key %d is not supported for this reader device!", key);
            break;
    }
    return kStatusOk;
}

void AlsaReader::Close() {
    if (in_pcm_ == nullptr) return;
    pcm_close(in_pcm_);
    ALOGI("pcm closed.");
    in_pcm_ = nullptr;

#ifdef ENABLE_DEBUG_MODE
    if (debug_mode_enabled_) {
        // Disable DSP debug mode through IPC.
        int debug_mode = 0;
        int rc =
            client_.aas_command(NULL, ASP_CMD_SET_DSP_OVERWRITE_MIC0, sizeof(int), &debug_mode, 0, NULL);
        if (rc) {
            ALOGE("%s: Failed to disable dsp debug mode. error %d", __FUNCTION__, rc);
        }
    }
#endif  // ENABLE_DEBUG_MODE
}

ssize_t AlsaReader::Read(::std::vector<::std::vector<int8_t>>& buffers) {
    if (buffers.size() != audio_config_.size()) {
        ALOGE("buffer size error!");
        return -1;
    }

    if (pcm_read(in_pcm_, interleaved_data_.data(), interleaved_data_.size()) < 0) {
        ::std::string error_string;
        auto err_str = pcm_get_error(in_pcm_);
        if (err_str) {
            error_string = err_str;
        } else {
            error_string = "<unknown>";
        }
        Close();
        ALOGI("pcm closed. error: %s", error_string.c_str());
        return -1;
    }

    // TEMPORARY DEBUG PATCH: Dump PCM read results to file
    bool dump_enabled = property_get_bool("persist.vendor.ff.pcm.dump.enable", 0);
    static std::ofstream dump_file;
    static bool dump_file_opened = false;
    static size_t dump_count = 0;
    static const size_t MAX_DUMP_COUNT = 7500; // Limit dumps to prevent huge files

    if (dump_enabled && !dump_file_opened) {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        char timestamp[64];
        strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", localtime(&time_t));

        std::string filename = "/data/vendor/pcm_dump_" + std::string(timestamp) + ".raw";
        dump_file.open(filename, std::ios::binary);
        if (dump_file.is_open()) {
            dump_file_opened = true;
            ALOGI("PCM dump enabled, writing to: %s", filename.c_str());
            ALOGI("PCM dump info - channels: %d, sample_rate: %d, format: %d, frame_size: %zu, bytes_per_frame: %zu",
                  channel_count_, audio_config_[0].sample_rate, audio_config_[0].format,
                  frame_size_, bytes_per_interleaved_frame_);
        } else {
            ALOGE("Failed to open PCM dump file: %s", filename.c_str());
        }
    }

    if (dump_enabled && dump_file_opened && dump_count < MAX_DUMP_COUNT) {
        dump_file.write(reinterpret_cast<const char*>(interleaved_data_.data()), interleaved_data_.size());
        dump_file.flush();
        dump_count++;

        if (dump_count >= MAX_DUMP_COUNT) {
            ALOGI("PCM dump limit reached (%zu), closing dump file", MAX_DUMP_COUNT);
            dump_file.close();
            dump_file_opened = false;
            dump_count = 0;
        }
    }

    // De-interlace the channels according to audio_config_.
    if (audio_config_.size() > 1) {
        for (size_t i = 0; i < frame_size_; ++i) {
            int offset = 0;
            for (size_t j = 0; j < audio_config_.size(); j++) {
                // copy the ith sample of the interleaved data to the jth stream.
                memcpy(buffers[j].data() + i * bytes_per_frame_[j],
                       interleaved_data_.data() + i * bytes_per_interleaved_frame_ + offset,
                       bytes_per_frame_[j]);
                offset += bytes_per_frame_[j];
            }
        }
    } else if (audio_config_.size() == 1) {
        memcpy(buffers[0].data(), interleaved_data_.data(), interleaved_data_.size());
    }

#ifdef ENABLE_DEBUG_MODE
    if (debug_mode_enabled_) {
        uint16_t* data = (uint16_t*)interleaved_data_.data();
        for (size_t i = 0; i < frame_size_; ++i) {
            // validate each sample of raw data channel
            uint16_t raw_sample = data[i * channel_count_ + raw_stream_index_];
            if (next_debug_sample_ != -1 && next_debug_sample_ != raw_sample) {
                ALOGW(
                    "Mismatch @ sample: 0x%08X, expected: 0x%08X, got: 0x%08X, diff: "
                    "0x%08X\n",
                    i, next_debug_sample_, raw_sample, ::std::abs(next_debug_sample_ - raw_sample));
            }
            next_debug_sample_ = (raw_sample + 1) & 0xFFFF;
        }
    }
#endif  // ENABLE_DEBUG_MODE
    return 0;
}

}  // namespace farfield
