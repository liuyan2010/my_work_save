/*
 * Copyright (c) 2020 - 2025 Amazon.com, Inc. or its affiliates. All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#define LOG_TAG "voicesearch_data_qualifier"
#include <utils/String8.h>
#include <log/log.h>
#include "voice_data_qualifier.h"

using namespace android;

#define GET_CURRENT_TIME_US(timevar)                  \
    {                                                 \
        struct timeval te;                            \
        gettimeofday(&te, NULL);                      \
        timevar = te.tv_sec * 1000000LL + te.tv_usec; \
    }

#define ARRAY_LENGTH(array) (sizeof((array)) / sizeof((array)[0]))

static const char* voice_badtimes_labels[] = {
    "0-10 times", "10-20 times", "20-30 times", "30-40 times", "40-50 times", ">50 times",
};

static const char* get_voice_badtimes_label(int counter) {
    int index = counter / 10;
    if (index < 0)
        index = 0;
    else if (index > (int)(ARRAY_LENGTH(voice_badtimes_labels) - 1))
        index = ARRAY_LENGTH(voice_badtimes_labels) - 1;
    return voice_badtimes_labels[index];
}

static const char* voice_vadtime_labels[] = {
    "0-100ms",   "100-200ms", "200-300ms", "300-400ms",  "400-500ms", "500-600ms",
    "600-700ms", "700-800ms", "800-900ms", "900-1000ms", ">1000ms",
};

static const char* get_voice_vadtime_label(int vadtime) {
    int index = vadtime / 100;
    if (index < 0)
        index = 0;
    else if (index > (int)(ARRAY_LENGTH(voice_vadtime_labels) - 1))
        index = ARRAY_LENGTH(voice_vadtime_labels) - 1;
    return voice_vadtime_labels[index];
}

static const char* voice_badrate_labels[] = {
    "<50%", "50%-60%", "60%-70%", "70%-80%", "80%-90%", "90%-100%",
};

static const char* get_voice_badrate_label(int badrate) {
    int index;

    if (badrate < 50)
        index = 0;
    else
        index = 1 + (badrate - 50) / 10;

    if (index > (int)(ARRAY_LENGTH(voice_badrate_labels) - 1))
        index = ARRAY_LENGTH(voice_badrate_labels) - 1;

    return voice_badrate_labels[index];
}

VoiceDataQualifier::VoiceDataQualifier(int sampleRate, int frameSize)
    : mSampleRate(sampleRate), mFrameSize(frameSize), mFrameSamples(mFrameSize / 2) {
    create();
}

VoiceDataQualifier::~VoiceDataQualifier() { destroy(); }

void VoiceDataQualifier::create() {
    mVadBuff = new int8_t[mFrameSize];
    if (mVadBuff == nullptr) {
        ALOGE("Allocatge mVadBuff failed");
        goto fail_exit;
    }

    mVadHandle = WebRtcVad_Create();
    if (mVadHandle == NULL) {
        ALOGE("WebRtcVad_Create() failed");
        goto fail_exit;
    }

    mNsxHandle = WebRtcNsx_Create();
    if (mNsxHandle == NULL) {
        ALOGE("WebRtcNsx_Create() failed");
        goto fail_exit;
    }

    if (WebRtcVad_Init(mVadHandle) < 0) {
        ALOGE("WebRtcVad_Init() failed");
        goto fail_exit;
    }

    if (WebRtcVad_set_mode(mVadHandle, 3) == -1) {
        ALOGE("WebRtcVad_set_mode() failed");
        goto fail_exit;
    }

    if (WebRtcNsx_Init(mNsxHandle, mSampleRate) < 0) {
        ALOGE("WebRtcNsx_Init() failed");
        goto fail_exit;
    }

    if (WebRtcNsx_set_policy(mNsxHandle, 3) < 0) {
        ALOGE("WebRtcNsx_set_policy() failed");
        goto fail_exit;
    }

    ALOGI("VoiceDataQualifier created");

    return;

fail_exit:
    if (mVadHandle) WebRtcVad_Free(mVadHandle);
    if (mNsxHandle) WebRtcNsx_Free(mNsxHandle);
    if (mVadBuff) delete mVadBuff;
    mVadHandle = nullptr;
    mNsxHandle = nullptr;
    mVadBuff = nullptr;
    return;
}

void VoiceDataQualifier::destroy() {
    if (mVadHandle) WebRtcVad_Free(mVadHandle);
    if (mNsxHandle) WebRtcNsx_Free(mNsxHandle);
    if (mVadBuff) delete mVadBuff;
    mVadHandle = nullptr;
    mNsxHandle = nullptr;
    mVadBuff = nullptr;
    ALOGI("VoiceDataQualifier destroyed");
}

void VoiceDataQualifier::start() {
    if (mVadHandle == nullptr || mNsxHandle == nullptr || mVadBuff == nullptr) return;
    mVadFramesMs = 0;
    mBadFramesMs = 0;
    mMaxVadFramesMs = 0;
    mMaxBadFramesMs = 0;
    mVadCount = 0;
    mBadCount = 0;
    mVadCurrent = 0;
    mBadCurrent = 0;
    mResetFrames = false;
    mNumFrames = 0;
    mTimeUsedUs = 0;
    mVoicePattern = "";
}

void VoiceDataQualifier::stop() {
    if (mVadHandle == nullptr || mNsxHandle == nullptr || mVadBuff == nullptr) return;
    vitals_extended_data extendedData = {{0}, {}};
    int badRate = 0;
    int timeUsedMs = (int)(mTimeUsedUs / 1000LL);

    /* In case there are no voice data frames we should not try further */
    if (mNumFrames == 0) {
        ALOGW("mNumFrames is zero, no voice search done?");
        return;
    }

    /* In case it didn't have bad frames at all */
    if (mMaxVadFramesMs < mVadFramesMs) mMaxVadFramesMs = mVadFramesMs;

    /* In case it didn't have good frames at all */
    if (mMaxBadFramesMs < mBadFramesMs) mMaxBadFramesMs = mBadFramesMs;

    /* Update mVoicePattern for the last iterations */
    if (mVadCurrent)
        mVoicePattern += std::to_string(mVadCurrent) + 'V';
    else if (mBadCurrent)
        mVoicePattern += std::to_string(mBadCurrent) + 'N';

    badRate = (mBadCount * 100) / mNumFrames;

    ALOGI("Received total %d frames (%d ms) - detection used %d ms (average %.3f ms per frame)",
          mNumFrames, (mNumFrames * VOICE_MS_TIME_PER_FRAME), timeUsedMs,
          (float)timeUsedMs / mNumFrames);
    ALOGI("Summary:[mMaxVadFramesMs %d mMaxBadFramesMs %d mVadCount %d mBadCount %d badRate %d]",
          mMaxVadFramesMs, mMaxBadFramesMs, mVadCount, mBadCount, badRate);
    ALOGI("Pattern:[%s]", mVoicePattern.c_str());

    VLOGE_SET(&extendedData, "voice-badrate", get_voice_badrate_label(badRate),
              VITALS_EXT_DIMENSION);
    VLOGE_SET(&extendedData, "voice-vadtime", get_voice_vadtime_label(mMaxVadFramesMs),
              VITALS_EXT_DIMENSION);
    if (badRate >= MAX_FRAME_BAD_RATE) {
        mBadVoiceCount++;
        ALOGW("Detected bad voice, longest voice time %d ms (continuous bad %d)", mMaxVadFramesMs,
              mBadVoiceCount);
        VLOGE_SET(&extendedData, "voice-badtimes", get_voice_badtimes_label(mBadVoiceCount),
                  VITALS_EXT_DIMENSION);
        VLOGEC("Vlog", "remote-wireless", "bt-ble-voicesearch", "bad-voice-detected", 1, "count", NULL,
               &extendedData);
    } else {
        mBadVoiceCount = 0;
        VLOGE_SET(&extendedData, "voice-badtimes", get_voice_badtimes_label(mBadVoiceCount),
                  VITALS_EXT_DIMENSION);
        VLOGEC("Vlog", "remote-wireless", "bt-ble-voicesearch", "vad-voice-detected", 1, "count", NULL,
               &extendedData);
    }
}

void VoiceDataQualifier::detect(int8_t* frame) {
    if (mVadHandle == nullptr || mNsxHandle == nullptr || mVadBuff == nullptr) return;
    int vad = 0;
    uint64_t startTime = 0;
    uint64_t stopTime = 0;
    const short* inA[2] = {(short*)frame, NULL};
    const short* outA[2] = {(short*)mVadBuff, NULL};

    GET_CURRENT_TIME_US(startTime);

    // Do Noise Suppressing to filter out any noise
    WebRtcNsx_Process(mNsxHandle, (const short* const*)inA, 1, (short* const*)outA);

#if defined(DEBUG_VOICE_NOISE_LEVEL)
    // Hack WebRtc API to cast mNsxHandle into NoiseSuppressionFixedC pointer
    // to get some WebRtc internal variable to know the noise level and speech
    // probability for this frame of voice data.
    NoiseSuppressionFixedC* nsx = (NoiseSuppressionFixedC*)mNsxHandle;
    ALOGD("whiteNoiseLevel=%d priorNonSpeechProb=%d vad=%d", nsx->whiteNoiseLevel,
          nsx->priorNonSpeechProb, vad);
#endif

    // Use the Noise Suppressed voice data to do VAD and see if we see speech
    vad = WebRtcVad_Process(mVadHandle, mSampleRate, (short*)mVadBuff, (size_t)mFrameSamples);

    mNumFrames++;

    if (vad) {
        /* Save the longest continuous bad voice time */
        if (mMaxBadFramesMs < mBadFramesMs) mMaxBadFramesMs = mBadFramesMs;
        if (mBadCurrent) {
            mVoicePattern += std::to_string(mBadCurrent) + 'N';
            mBadCurrent = 0;
        }
        mResetFrames = true;
        mVadFramesMs += VOICE_MS_TIME_PER_FRAME;
        mVadCount++;
        mVadCurrent++;
    } else {
        if (mVadCurrent) {
            mVoicePattern += std::to_string(mVadCurrent) + 'V';
            mVadCurrent = 0;
        }
        if (mResetFrames) {
            /* Save the longest continuous good voice time */
            if (mMaxVadFramesMs < mVadFramesMs) mMaxVadFramesMs = mVadFramesMs;
            mResetFrames = false;
            mVadFramesMs = 0;
            mBadFramesMs = 0;
        }
        mBadFramesMs += VOICE_MS_TIME_PER_FRAME;
        mBadCount++;
        mBadCurrent++;
    }

    GET_CURRENT_TIME_US(stopTime);

    mTimeUsedUs += (stopTime - startTime);

    return;
}