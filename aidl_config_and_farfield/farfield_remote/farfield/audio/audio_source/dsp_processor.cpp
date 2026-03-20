/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "dsp_processor.h"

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
namespace {}

bool DspProcessor::Open(const ::std::vector<FfAudioConfig>& in_config,
                        const ::std::vector<FfAudioConfig>& out_config, size_t period_size_ms,
                        int mode) {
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

    // Voice pipeline is running on SoC which uses 1ch mic0 as mic and 1ch downmix ref as reference.
    for (size_t i = 0; i < in_config_.size(); i++) {
        if (in_config_[i].name == "raw") {
            mic_raw_index_ = i;
            mic_frames_ = in_config_[i].sample_rate * period_size_ms / 1000;
            ALOGI("raw mic channel index %d", mic_raw_index_);
        } else if (in_config_[i].name == "ref_downmix") {
            ref_downmix_index_ = i;
            ref_frames_ = in_config_[i].sample_rate * period_size_ms / 1000;
            ALOGI("downmixed ref channel index %d", ref_downmix_index_);
        }
    }
    for (size_t i = 0; i < out_config_.size(); i++) {
        if (out_config_[i].name == "voice_comm") {
            voice_index_ = i;
            ALOGI("voice_comm channel index %d", voice_index_);
        }
    }

    // Pre-caculate
    in_bytes_per_sample_.resize(0);
    for (auto& c : in_config) {
        size_t bytes_per_sample = audio_bytes_per_frame(c.channel_count, c.format);
        size_t bytes = c.sample_rate * period_size_ms / 1000 * bytes_per_sample;
        total_in_bytes_ += bytes;
        in_bytes_per_sample_.push_back(bytes_per_sample);
        in_channel_count_ += c.channel_count;
        if (c.name == "raw") {
            mic_ref_in_bytes_ += bytes;
            mic_bytes_per_sample_ = bytes_per_sample;
        } else if (c.name == "ref_downmix") {
            mic_ref_in_bytes_ += bytes;
            ref_bytes_per_sample_ = bytes_per_sample;
        }
    }
    mic_ref_data_ = ::std::vector<int8_t>(mic_ref_in_bytes_, 0);
    in_sample_count_ = in_config_[0].sample_rate * period_size_ms / 1000;
    for (auto& c : out_config) {
        out_channel_count_ += c.channel_count;
    }

    // Pre-allocate buffers
    if (mode_ == kDataCollectionMode) {
        out_data_ = ::std::vector<int16_t>(
            out_config[0].sample_rate * period_size_ms / 1000 * out_channel_count_, 0);
        interleaved_data_ = ::std::vector<int8_t>(total_in_bytes_, 0);
    }

    return true;
}

void DspProcessor::Close() {
    if (asp_dc_pipeline_) {
        client_.aas_destroy_pipeline(asp_dc_pipeline_);
        asp_dc_pipeline_ = 0;
    }

    ::std::unique_lock<::std::mutex> lk(cmd_mutex);
    if (asp_voice_pipeline_) {
        client_.aas_destroy_pipeline(asp_voice_pipeline_);
        asp_voice_pipeline_ = 0;
    }
}

ssize_t DspProcessor::ProcessDc(const ::std::vector<::std::vector<int8_t>>& in_buffers,
                                ::std::vector<::std::vector<int16_t>>& out_buffers) {
    if (in_buffers.size() != in_config_.size() || out_buffers.size() != out_config_.size()) {
        ALOGE("buffer size error!");
        return -1;
    }

    // DC pipeline takes interleaved data as input. Copy input streams into interleaved buffer.
    int8_t* dst = interleaved_data_.data();
    for (size_t j = 0; j < in_sample_count_; j++) {
        for (size_t i = 0; i < in_config_.size(); i++) {
            // Offset of the ith input stream sample to be copied into interleaved data.
            size_t src_offset = j * in_bytes_per_sample_[i];
            memcpy(dst, in_buffers[i].data() + src_offset, in_bytes_per_sample_[i]);
            dst += in_bytes_per_sample_[i];
        }
    }

    if (!asp_dc_pipeline_) {
        asp_dc_pipeline_ = client_.aas_create_pipeline(AspPipelineType::ASP_PIPELINE_TYPE_DATA_COLLECT, in_config_[0].format,
                                               in_channel_count_, in_config_[0].sample_rate,
                                               AUDIO_FORMAT_PCM_16_BIT, out_channel_count_,
                                               out_config_[0].sample_rate);
        if (!asp_dc_pipeline_) {
            ALOGE("Creating asp data collection pipeline failed!");
        }
    }
    // Process data
    size_t in_frames_byte_count = total_in_bytes_;
    size_t out_frames_byte_count = out_data_.size() * sizeof(int16_t);
    size_t out_bytes = out_frames_byte_count;
    struct timespec tstamp = {0, 0};
    int ret = client_.aas_process(asp_dc_pipeline_, interleaved_data_.data(), total_in_bytes_, &in_frames_byte_count,
                          out_data_.data(), &out_bytes, &out_frames_byte_count, 0, tstamp);
    if (ret != 0) {
        ALOGE("%s asp_process failed: %d", __FUNCTION__, ret);
        return -1;
    }

    // Output channel mapping of asp data collection pipeline must match out_config_.
    // ch0 - Asr
    // ch1 - Voip Tx
    // ch2 - Sww
    for (size_t i = 0; i < out_data_.size(); ++i) {
        size_t stream_index = i % out_channel_count_;
        size_t offset = i / out_channel_count_;
        out_buffers[stream_index][offset] = out_data_[i];
    }
    return 0;
}

ssize_t DspProcessor::ProcessNormal(const ::std::vector<::std::vector<int8_t>>& in_buffers,
                                    ::std::vector<::std::vector<int16_t>>& out_buffers) {
    if (in_buffers.size() != in_config_.size() || out_buffers.size() != out_config_.size()) {
        ALOGE("buffer size error!");
        return -1;
    }

    {
        ::std::unique_lock<::std::mutex> lk(cmd_mutex);
        if (!asp_voice_pipeline_ && voip_enabled_ && voice_index_ >= 0) {
            auto& mic_config = in_config_[mic_raw_index_];
            // Create VOICE pipeline
            asp_voice_pipeline_ = client_.aas_create_pipeline(
                AspPipelineType::ASP_PIPELINE_TYPE_VOICE, mic_config.format, mic_config.channel_count,
                mic_config.sample_rate, AUDIO_FORMAT_PCM_16_BIT, 1,
                out_config_[voice_index_].sample_rate);
            if (!asp_voice_pipeline_) {
                ALOGE("create voice pipeline fail!");
            }
        }
    }

    // Copy data from the input buffer to the output buffer.
    for (size_t i = 0; i < in_buffers.size(); i++) {
        auto& c_in = in_config_[i];
        for (size_t j = 0; j < out_buffers.size(); j++) {
            auto& c_out = out_config_[j];
            if (c_in.name != c_out.name) {
                continue;
            }

            auto& in = in_buffers[i];
            auto& out = out_buffers[j];
            // Input buffer size of stream at index i
            if (in.size() != out.size() * sizeof(int16_t)) {
                ALOGE("%s out buffer size (%d) doesn't match input buffer size (%d)!",
                      c_out.name.c_str(), out.size() * sizeof(int16_t), in.size());
                return -1;
            }

            memcpy(out.data(), in.data(), out.size() * sizeof(int16_t));
        }
    }

    // Process voip Tx and copy the AFE output into corresponding VoIP Tx output buffer.
    {
        ::std::unique_lock<::std::mutex> lk(cmd_mutex);
        if (asp_voice_pipeline_ && voip_enabled_ && voice_index_ >= 0) {
            struct timespec tstamp = {0, 0};
            // reconstruct mic and ref as AFE input
            int mic_offset = 0;
            int ref_offset = 0;
            int mic_ref_offset = 0;
            for (size_t i = 0; i < mic_frames_; ++i) {
                memcpy(mic_ref_data_.data() + mic_ref_offset, in_buffers[mic_raw_index_].data() + mic_offset, mic_bytes_per_sample_);
                mic_offset += mic_bytes_per_sample_;
                mic_ref_offset += mic_bytes_per_sample_;
                memcpy(mic_ref_data_.data() + mic_ref_offset, in_buffers[ref_downmix_index_].data() + ref_offset, ref_bytes_per_sample_);
                ref_offset += ref_bytes_per_sample_;
                mic_ref_offset += ref_bytes_per_sample_;
             }

            size_t in_frames = mic_frames_;
            size_t out_frames = in_frames;
            size_t out_bytes = mic_ref_offset;

            // Processing
            int ret = client_.aas_process(asp_voice_pipeline_, mic_ref_data_.data(), mic_ref_in_bytes_, &in_frames,
                                          out_buffers[voice_index_].data(), &out_bytes, &out_frames, 0, tstamp);
            if (ret != 0) {
                ALOGE("%s asp_process failed: %d", __FUNCTION__, ret);
            }
        }
    }
    return 0;
}

ssize_t DspProcessor::Process(const ::std::vector<::std::vector<int8_t>>& in_buffers,
                              ::std::vector<::std::vector<int16_t>>& out_buffers) {
    if (mode_ == kDataCollectionMode) {
        return ProcessDc(in_buffers, out_buffers);
    }
    return ProcessNormal(in_buffers, out_buffers);
}

void DspProcessor::Set(uint32_t key, int value) {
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
            ALOGI("VoIP mode is %s.", value ? "enabled" : "disabled");
            break;
        }
        default:
            ALOGI("Processor doesn't support key %d", key);
            break;
    }
}

}  // namespace farfield
