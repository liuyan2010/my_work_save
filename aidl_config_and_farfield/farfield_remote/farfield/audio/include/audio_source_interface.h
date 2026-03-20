/*
 * Copyright (c) 2022 - 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#include <hardware/audio.h>

namespace farfield {

class AudioSourceInterface {
   public:
    // Opens the mic voice comm stream and fills in the audio_stream_in struct.
    virtual bool OpenVoiceComm(struct audio_stream_in* stream_in) = 0;
    // Opens the mic raw data stream and fills in the audio_stream_in struct.
    virtual bool OpenRaw(struct audio_stream_in* stream_in) = 0;
    // Opens the interleaved asr and ref stream and fills in the audio_stream_in struct.
    virtual bool OpenInterleavedAsrRef(struct audio_stream_in* stream_in) = 0;
    // Closes the mic voice comm stream.
    virtual void CloseVoiceComm() = 0;
    // Closes the mic raw data stream.
    virtual void CloseRaw() = 0;
    // Closes the interleaved asr and ref stream.
    virtual void CloseInterleavedAsrRef() = 0;
    // Update voip state.
    virtual void SetVoipState(bool on) = 0;
    // Check if voice wakeup is supported by the hardware.
    virtual bool IsVoiceWakeupSupported() = 0;
    // Enable or disable voice wakeup feature.
    virtual bool SetVoiceWakeupEnabled(bool enabled) = 0;

    static AudioSourceInterface* GetInstance();

   protected:
    // Disallow interface delete.
    virtual ~AudioSourceInterface() {}
};

}  // namespace farfield
