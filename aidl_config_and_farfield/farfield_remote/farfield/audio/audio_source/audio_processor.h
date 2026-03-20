/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#pragma once

#include "ff_common_defs.h"

namespace farfield {

// Interface for audio stream processors (e.g. mic stream, reference loopback stream) that process
// input samples and provide desired output for upper level.
class AudioProcessor {
   public:
    virtual ~AudioProcessor() {}

    enum ProcessorType { kProcessorTypeDsp, kProcessorTypeDspless };

    // Creates a new processor with the specified type.
    static ::std::unique_ptr<AudioProcessor> Create(ProcessorType type);

    // Opens audio processor with specified audio format and processing mode. Open and Close must
    // not be called concurrently.
    virtual bool Open(const ::std::vector<FfAudioConfig>& in_config,
                      const ::std::vector<FfAudioConfig>& out_config, size_t period_size_ms,
                      int mode) = 0;

    // Closes the processor.
    virtual void Close() = 0;

    // Processes audio data with a length of one period size. Returns 0 on success or -1 on error.
    // The number and format of input streams and out streams are defined by the audio config.
    // Input streams may have different bit depths, such as 16, 24, or 32. 'int8_t' is used for
    // input buffer to simplify the interface. Input streams must have same byte order as the host
    // that processes the data.
    // The output streams have a fixed bit depth of 16 bits.
    virtual ssize_t Process(const ::std::vector<::std::vector<int8_t>>& in_buffers,
                            ::std::vector<::std::vector<int16_t>>& out_buffers) = 0;

    // Set processor specific parameters.
    virtual void Set(uint32_t key, int value) = 0;
};

}  // namespace farfield
