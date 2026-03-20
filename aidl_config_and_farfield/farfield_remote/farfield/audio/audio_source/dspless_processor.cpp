/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "dspless_processor.h"

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <chrono>
#include <thread>

#include <tinyalsa/asoundlib.h>
#include <system/audio.h>

#include "misc_utils.h"

#undef LOG_TAG
#define LOG_TAG "audio_processor"

namespace farfield {
bool DsplessProcessor::Open(const ::std::vector<FfAudioConfig>& in_config,
                            const ::std::vector<FfAudioConfig>& out_config, size_t period_size_ms,
                            int mode) {
    ALOGE("DSPless processor open!");
    if (!in_config.size() || !out_config.size()) {
        ALOGE("Audio config cannot be empty!");
        return false;
    }
    if (period_size_ms == 0) {
        ALOGE("Period size cannot be 0!");
        return false;
    }
    in_config_ = in_config;
    out_config_ = out_config;
    mode_ = mode;

    for (size_t i = 0; i < in_config_.size(); i++) {
        if (in_config_[i].name == "mic") {
            mic_config_ = in_config[i];
            mic_index_ = i;
        } else if (in_config_[i].name == "ref") {
            ref_config_ = in_config[i];
            ref_index_ = i;
        }
    }
    for (size_t i = 0; i < out_config_.size(); i++) {
        if (out_config_[i].name == "asr") {
            asr_index_ = i;
        } else if (out_config_[i].name == "voice_comm") {
            voice_index_ = i;
        } else if (out_config_[i].name == "sww") {
            sww_index_ = i;
        }
    }
    if (mic_index_ < 0 || asr_index_ < 0) {
        ALOGE("Input streams must include mic. Out streams must have asr.");
        return false;
    }

    mic_frames_ = mic_config_.sample_rate * period_size_ms / 1000;
    ref_frames_ = ref_config_.sample_rate * period_size_ms / 1000;
    in_bytes_ = mic_frames_ * audio_bytes_per_sample(mic_config_.format) * mic_config_.channel_count;
    out_bytes_ = mic_frames_ * audio_bytes_per_sample(out_config_[asr_index_].format)
                     * out_config_[asr_index_].channel_count;
    return true;
}

void DsplessProcessor::Close() {
    if (asp_asr_pipeline_) {
        client_.aas_destroy_pipeline(asp_asr_pipeline_);
        asp_asr_pipeline_ = 0;
    }
    ::std::unique_lock<::std::mutex> lk(cmd_mutex);
    if (asp_voice_pipeline_) {
        client_.aas_destroy_pipeline(asp_voice_pipeline_);
        asp_voice_pipeline_ = 0;
    }
}

ssize_t DsplessProcessor::Process(const ::std::vector<::std::vector<int8_t>>& in_buffers,
                                  ::std::vector<::std::vector<int16_t>>& out_buffers) {
    if (in_buffers.size() != in_config_.size() || out_buffers.size() != out_config_.size()) {
        ALOGE("buffer size error!");
        return -1;
    }

    if (!asp_asr_pipeline_) {
        // Create ASR pipieline
        asp_asr_pipeline_ =
            client_.aas_create_pipeline(AspPipelineType::ASP_PIPELINE_TYPE_ASR, mic_config_.format,
                                mic_config_.channel_count, mic_config_.sample_rate,
                                AUDIO_FORMAT_PCM_16_BIT, 1, out_config_[asr_index_].sample_rate);
        if (!asp_asr_pipeline_) {
            ALOGE("create asr pipeline fail!");
            return -1;
        }
    }
    {
        ::std::unique_lock<::std::mutex> lk(cmd_mutex);
        if (!asp_voice_pipeline_ && voip_enabled_ && voice_index_ >= 0) {
            // Create VOICE pipeline
            asp_voice_pipeline_ = client_.aas_create_pipeline(
                AspPipelineType::ASP_PIPELINE_TYPE_VOICE, mic_config_.format, mic_config_.channel_count,
                mic_config_.sample_rate, AUDIO_FORMAT_PCM_16_BIT, 1,
                out_config_[voice_index_].sample_rate);
            if (!asp_voice_pipeline_) {
                ALOGE("create voice pipeline fail!");
                return -1;
            }
        }
    }

    struct timespec tstamp = {0, 0};

    size_t in_frames = mic_frames_;
    size_t out_frames = in_frames;
    size_t in_bytes = in_bytes_;
    size_t out_bytes = out_bytes_;

    // Processing asr
    int ret = client_.aas_process(asp_asr_pipeline_, in_buffers[mic_index_].data(), in_bytes, &in_frames,
                                  out_buffers[asr_index_].data(), &out_bytes, &out_frames, 0, tstamp);
    if (ret != 0) {
        ALOGE("%s asp_process failed: %d", __FUNCTION__, ret);
        return -1;
    }

    // Processing voice data only during a voice call

    {
        ::std::unique_lock<::std::mutex> lk(cmd_mutex);
        if (voip_enabled_ && asp_voice_pipeline_ != 0 && voice_index_ >= 0) {

            int ret = client_.aas_process(asp_voice_pipeline_, in_buffers[mic_index_].data(), in_bytes, &in_frames,
                                          out_buffers[voice_index_].data(), &out_bytes, &out_frames, 0, tstamp);
            if (ret != 0) {
                ALOGE("%s asp_process failed: %d", __FUNCTION__, ret);
                return -1;
            }
        }
    }

    // multi-channel ref to 1ch mono average out
    // FIXME: asp receives mic + ref as input and extract streams inside libasp. The mic stream here
    // includes 2 ch mic + 6 ch ref. The channel number needs to be configurable later.
    size_t ref_ch_start = kMicCount;
    if (sww_index_ >= 0) {
        int16_t* dst = out_buffers[sww_index_].data();
        ssize_t ref_channels = kRefCount;
        const int16_t* ref_buffer = reinterpret_cast<const int16_t*>(in_buffers[mic_index_].data());
        for (size_t i = 0; i < out_buffers[sww_index_].size(); i++) {
            int32_t avg = 0;
            // average of ref channels
            for (size_t j = ref_ch_start; j < mic_config_.channel_count; j++) {
                avg += ref_buffer[i * mic_config_.channel_count + j];
            }
            avg /= ref_channels;
            *dst++ = static_cast<int16_t>(avg);
        }
    }
    return 0;
}

void DsplessProcessor::Set(uint32_t key, int value) {
    switch (key) {
        case kVoipState: {
            ::std::unique_lock<::std::mutex> lk(cmd_mutex);
            voip_enabled_ = value;
            // Destroy the voice pipeline when the call stops. ASP assumes the voice pipeline would
            // be destroyed when call ends and uploads voip metrics only when the pipeline is
            // destroyed.
            if (!voip_enabled_ && asp_voice_pipeline_) {
                client_.aas_destroy_pipeline(asp_voice_pipeline_);
                asp_voice_pipeline_ = 0;
            }
            break;
        }
        default:
            ALOGI("Processor doesn't support key %d", key);
            break;
    }
}

}  // namespace farfield
