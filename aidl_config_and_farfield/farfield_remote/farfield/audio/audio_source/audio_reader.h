/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#pragma once

#include <vector>

#include "ff_common_defs.h"

namespace farfield {

class AudioReader {
   public:
    enum ReaderType { kReaderTypeAlsa, kReaderTypeMicRefSync };

    // Creates a new reader with the specified type.
    static ::std::unique_ptr<AudioReader> Create(ReaderType type);

    // Opens audio reader with specified audio configuration. Open and Close must not be called
    // concurrently.
    virtual bool Open(const ::std::vector<FfAudioConfig>& audio_config, size_t period_size_ms) = 0;

    // Closes the mic ref sync driver. Open and Close must not be calle concurrently.
    virtual void Close() = 0;

    // Reads input audio samples with a length of one period size. Returns 0 on success -1 on error.
    virtual ssize_t Read(::std::vector<::std::vector<int8_t>>& buffers) = 0;

    // Sets reader specific parameters. e.g. sound card id, debug mode.
    // Returns kStatusOk on success or kStatusFailed on error.
    virtual FfStatus Set(uint32_t key, int value) = 0;

    virtual ~AudioReader() {}
};

}  // namespace farfield
