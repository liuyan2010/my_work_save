/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#include "audio_processor.h"

#include "AudioAlgoClient.h"

namespace farfield {

class DsplessProcessor : public AudioProcessor {
   public:
    ~DsplessProcessor() override { Close(); }
    bool Open(const ::std::vector<FfAudioConfig>& in_config,
              const ::std::vector<FfAudioConfig>& out_config, size_t peroid_size_ms,
              int mode) override;
    void Close() override;
    ssize_t Process(const ::std::vector<::std::vector<int8_t>>& in_buffers,
                    ::std::vector<::std::vector<int16_t>>& out_buffers) override;
    void Set(uint32_t key, int value) override;

   private:
    void PrepareMicCal();

    // Audio config for input streams.
    ::std::vector<FfAudioConfig> in_config_;
    // Audio config for output streams.
    ::std::vector<FfAudioConfig> out_config_;
    // Audio config for mic stream.
    FfAudioConfig mic_config_;
    // Audio config for ref stream.
    FfAudioConfig ref_config_;
    // Mic stream index from the input streams.
    ssize_t mic_index_{-1};
    // Ref stream index from the input streams.
    ssize_t ref_index_{-1};
    // Mic sample count within one period.
    size_t mic_frames_{0};
    // Ref sample count within one period.
    size_t ref_frames_{0};
    // mic and ref input data size in bytes within one period.
    size_t in_bytes_{0};
    // asr output data size in bytes within one period.
    size_t out_bytes_{0};
    // Asr stream index from the output streams.
    ssize_t asr_index_{-1};
    // Voice stream index from the output streams.
    ssize_t voice_index_{-1};
    // Sww stream index from the output streams.
    ssize_t sww_index_{-1};
    AudioAlgoClient client_;
    // ASR pipeline.
    int64_t asp_asr_pipeline_{0};
    // Voice Tx pipeline.
    int64_t asp_voice_pipeline_{0};
    bool voip_enabled_{false};
    // Processing mode.
    int mode_{-1};

    // Protect data shared by command thread and data processing thread.
    ::std::mutex cmd_mutex;
};

}  // namespace farfield

