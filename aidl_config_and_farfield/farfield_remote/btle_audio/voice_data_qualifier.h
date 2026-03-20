/*
 * Copyright (c) 2020 - 2025 Amazon.com, Inc. or its affiliates. All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifndef VOICE_DATA_QUALIFIER_H
#define VOICE_DATA_QUALIFIER_H

#include <utils/StrongPointer.h>
#include "webrtc/common_audio/vad/include/webrtc_vad.h"
#include "webrtc/common_audio/signal_processing/include/signal_processing_library.h"
#include "webrtc/modules/audio_processing/ns/noise_suppression_x.h"
#include "webrtc/modules/audio_processing/ns/defines.h"
#include "webrtc/modules/audio_processing/ns/nsx_core.h"

class VoiceDataQualifier {
   public:
    VoiceDataQualifier(int sampleRate, int frameSize);
    virtual void start();
    virtual void stop();
    virtual void detect(int8_t* frame);
    virtual ~VoiceDataQualifier();

   private:
    static constexpr int MIN_MS_TIME_GOOD_VOICE = 300;
    static constexpr int MAX_FRAME_BAD_RATE = 70;
    static constexpr int VOICE_MS_TIME_PER_FRAME = 20;
    static constexpr int MAX_PATTERN_LENGTH = 512;
    void create();
    void destroy();
    VadInst* mVadHandle;
    NsxHandle* mNsxHandle;
    int mSampleRate;
    int mFrameSize;
    int mFrameSamples;
    int mBadVoiceCount;
    int8_t* mVadBuff;
    int mVadFramesMs = 0;
    int mBadFramesMs = 0;
    int mMaxVadFramesMs = 0;
    int mMaxBadFramesMs = 0;
    int mVadCount = 0;
    int mBadCount = 0;
    int mVadCurrent = 0;
    int mBadCurrent = 0;
    int mNumFrames = 0;
    bool mResetFrames = false;
    uint64_t mTimeUsedUs = 0;
    std::string mVoicePattern = "";
};
#endif