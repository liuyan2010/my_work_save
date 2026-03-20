/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "audio_reader.h"

#include <tinyalsa/asoundlib.h>
#include "AudioAlgoClient.h"

namespace farfield {

class AlsaReader : public AudioReader {
   public:
    ~AlsaReader() override;
    bool Open(const ::std::vector<FfAudioConfig>& audio_config, size_t period_size_ms) override;
    void Close() override;
    ssize_t Read(::std::vector<::std::vector<int8_t>>& buffers) override;
    FfStatus Set(uint32_t key, int value) override;

   private:
    ::std::vector<FfAudioConfig> audio_config_;
    struct pcm* in_pcm_{nullptr};
    int card_id_{-1};
    int device_id_{-1};
    // The total channel number for streams defined by audio_config.
    size_t channel_count_{0};
    // Period count for alsa configuration.
    size_t period_count_{4};
    // Sample count in one period.
    size_t frame_size_{0};
    // Buffer of pcm_read.
    ::std::vector<int8_t> interleaved_data_;
    // Number of bytes per frame for each stream as defined in audio_config.
    ::std::vector<size_t> bytes_per_frame_;
    size_t bytes_per_interleaved_frame_{0};
#ifdef ENABLE_DEBUG_MODE
    ssize_t raw_stream_index_{-1};
    bool debug_mode_enabled_{false};
    int next_debug_sample_{-1};
    AudioAlgoClient client;
#endif
};

}  // namespace farfield
