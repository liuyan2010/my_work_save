/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#include "audio_processor.h"

#include "AudioAlgoClient.h"

namespace farfield {

class DspProcessor : public AudioProcessor {
   public:
    ~DspProcessor() override { Close(); }
    bool Open(const ::std::vector<FfAudioConfig>& in_config,
              const ::std::vector<FfAudioConfig>& out_config, size_t period_size_ms,
              int mode) override;
    void Close() override;
    ssize_t Process(const ::std::vector<::std::vector<int8_t>>& in_buffers,
                    ::std::vector<::std::vector<int16_t>>& out_buffers) override;
    void Set(uint32_t key, int value) override;

   private:
    // Processes one peroid size of  data in data collection mode. Returns 0 on success or -1 on
    // error.
    ssize_t ProcessDc(const ::std::vector<::std::vector<int8_t>>& in_buffers,
                      ::std::vector<::std::vector<int16_t>>& out_buffers);
    // Processes one period size of  data in normal production mode. Returns 0 on success or -1 on
    // error.
    ssize_t ProcessNormal(const ::std::vector<::std::vector<int8_t>>& in_buffers,
                          ::std::vector<::std::vector<int16_t>>& out_buffers);
    // Audio config for input streams
    ::std::vector<FfAudioConfig> in_config_;
    // Audio config for output streams
    ::std::vector<FfAudioConfig> out_config_;

    // Size of one sample from each input stream, measured in bytes.
    ::std::vector<size_t> in_bytes_per_sample_;

    // Buffers for processing pipelines.
    ::std::vector<int16_t> out_data_;
    ::std::vector<int8_t> interleaved_data_;
    ::std::vector<int8_t> mic_ref_data_;

    // Size of one period input data, measured in bytes.
    size_t total_in_bytes_{0};

    // Sample count of one period input data.
    size_t in_sample_count_{0};

    // Total channel count of input and output streams.
    size_t in_channel_count_{0};
    size_t out_channel_count_{0};

    // Processing mode.
    int mode_{-1};

    // Mic raw stream index from the input streams.
    ssize_t mic_raw_index_{-1};
    // index of dowmmixed ref stream from the input streams.
    ssize_t ref_downmix_index_{-1};
    // Voice stream index from the output streams.
    ssize_t voice_index_{-1};
    // Raw mic sample count within one period.
    size_t mic_frames_{0};
    // Ref sample count within one period.
    size_t ref_frames_{0};
    // Mic and ref input size in bytes within one period.
    size_t mic_ref_in_bytes_{0};
    // Mic bytes per sample
    size_t mic_bytes_per_sample_{0};
    // Ref bytes per sample
    size_t ref_bytes_per_sample_{0};

    AudioAlgoClient client_;
    // Asp data collection pipeline
    int64_t asp_dc_pipeline_{0};
    // Voice Tx pipeline.
    int64_t asp_voice_pipeline_{0};

    bool voip_enabled_{false};

    // Protect data shared by command thread and data processing thread.
    ::std::mutex cmd_mutex;
};

}  // namespace farfield
