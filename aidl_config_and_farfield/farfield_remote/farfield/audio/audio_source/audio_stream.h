/*
 * Copyright (c) 2019 - 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#include <stdint.h>
#include <memory>
#include <chrono>

namespace farfield {

class AudioStream {
   public:
    AudioStream();
    ~AudioStream();

    // Initializes this object.
    // May not be called concurrently with other calls.
    void Start();
    // Closes the card and releases resources.
    // May not be called concurrently with other calls.
    void Close();
    // Returns true if the samples are valid as opposed to fake silence.
    // Samples are only valid when we are getting read mic audio data.
    bool GetSamplesValid() const;

    // Reads the voice comm channel. Returns the number of samples read.
    size_t ReadVoiceCommSamples(size_t max_sample_count, int16_t* samples);
    // Reads the raw data channel. Returns the number of samples read.
    size_t ReadRawSamples(size_t max_sample_count, int16_t* samples);

    // Interleaved read method that returns ASR and REF data together
    // Returns interleaved samples with ASR on channel 0 and REF on channel 1
    // max_sample_count is the total samples requested (for stereo: samples_per_channel * 2)
    // Returns the total number of samples read (samples_per_channel * 2)
    size_t ReadInterleavedAsrRefSamples(size_t max_sample_count, int16_t* interleaved_samples);

    // Returns the size of the read buffer in frames. Frame size depends on number
    // of channels.
    size_t GetReadBufferSizeFrames() const;
    // Returns the sampling rate.
    size_t GetSamplingRate() const;

    // Set VoIP stream state on or off.
    void SetVoipState(bool on);

    // Wait for data to be available (used by in_read for condition variable approach)
    // Returns true if data became available, false if timeout occurred
    bool WaitForDataAvailable(const std::chrono::milliseconds timeout);

    // Flush ASR and REF buffers to prevent reading stale historical data
    // This should be called when opening ASR and REF interleaved streams
    void FlushAsrRefBuffers();

   private:
    struct Impl;
    ::std::unique_ptr<Impl> impl_;
};
}  // namespace farfield
