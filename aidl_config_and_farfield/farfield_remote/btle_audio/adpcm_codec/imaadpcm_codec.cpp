/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#define LOG_MODULE "IMAADPCM_Codec"
#include <cstdlib>
#include <cutils/log.h>
#include <memory>
#include "imaadpcm_codec.h"

#define RangeLimit(x, min, max) ((x) < (min) ? (min) : (x) > (max) ? (max) : (x))

TImaDecoder::TImaDecoder(int channels, int buffSize, int frameSize, int decodedSize, int sampleRate)
    : RemoteAudioDecoder(channels, buffSize, frameSize, decodedSize, sampleRate)
    , DECODE_LAST_OUTPUT(0)
    , DECODE_STEP_INDEX(0)
    , DECODE_ERRORS(0) {
}

TImaDecoder::~TImaDecoder() {
    DecoderDeinit();
}

const std::vector<int> TImaDecoder::DECODE_STEPS = {
        7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
        50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230,
        253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963,
        1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327,
        3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442,
        11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
        32767
};

const std::vector<int> TImaDecoder::DECODE_CHANGES = {
        -1, -1, -1, -1, 2, 4, 6, 8
};

int TImaDecoder::DecoderInit() {
    ALOGD(LOG_MODULE": IMA ADPCM Decoder Init");
    INIT_OK = true;
    DECODE_LAST_OUTPUT = 0;
    DECODE_STEP_INDEX = 0;
    DECODE_ERRORS = 0;
    return 0;
}

int TImaDecoder::DecoderReinit() {
    return DecoderInit();
}

int TImaDecoder::DecoderDeinit() {
    ALOGD(LOG_MODULE": IMA ADPCM Decoder Deinit");
    INIT_OK = false;
    return 0;
}

int TImaDecoder::RawDecode(int code) {
    int sampleValue = ((code & (DECODE_SIGN - 1)) << 1) | 1;
    sampleValue = ((DECODE_STEPS[DECODE_STEP_INDEX] * sampleValue) >> (DECODE_SHIFT + 1))
            & DECODE_MASK;
    if (code & DECODE_SIGN) {
        sampleValue = -sampleValue;
    }
    sampleValue += DECODE_LAST_OUTPUT;
    if (sampleValue < MIN_SAMPLE || sampleValue > MAX_SAMPLE) {
        int adjustMargin = (DECODE_STEPS[DECODE_STEP_INDEX] >> (DECODE_SHIFT + 1)) & DECODE_MASK;
        if (sampleValue < MIN_SAMPLE - adjustMargin || sampleValue > MAX_SAMPLE + adjustMargin) {
            ALOGW(LOG_MODULE"ADPCM_DECODER: SampleValue Invalid After Adjust : %d\n", sampleValue);
            DECODE_ERRORS++;
        }
        sampleValue = RangeLimit(sampleValue, MIN_SAMPLE, MAX_SAMPLE);
    }
    DECODE_STEP_INDEX += DECODE_CHANGES[code & (DECODE_SIGN - 1)];
    DECODE_STEP_INDEX = RangeLimit(DECODE_STEP_INDEX, 0, DECODE_MAX_STEP_INDEX);
    DECODE_LAST_OUTPUT = sampleValue;
    return DECODE_LAST_OUTPUT;
}

int TImaDecoder::Decode(const unsigned char * pIn, int sizeIn, int16_t * pcm, int maxSize) {
    if(!pIn || !pcm || sizeIn <= 0 || maxSize <= 0 || !INIT_OK) {
        ALOGE(LOG_MODULE"ADPCM_DECODER: Decoder Intialized with Invalid Parameters : %d, %d, %d",
                sizeIn, maxSize, INIT_OK);
        return -1;
    }
    uint8_t byteRead = 0;
    uint16_t sample = 0;
    int sizeOut = 0;
    for (int i = 0; i < sizeIn; i++) {
        byteRead = (uint8_t)pIn[i];
        sample = RawDecode(byteRead >> 4);
        *pcm++ = sample;
        sizeOut++;
        sample = RawDecode(byteRead);
        *pcm++ = sample;
        sizeOut++;
    }
    if (DECODE_ERRORS > 0) {
        ALOGE(LOG_MODULE"ADPCM_DECODER: Decode Errors : %d. Samples is : %d",
                DECODE_ERRORS, sizeIn * 2);
    } else {
        ALOGD(LOG_MODULE"ADPCM_DECODER: Decode Success for Samples : %d", sizeIn * 2);
    }
    return sizeOut * 2;
}

bool TImaDecoder::InitDecoderDone() {
    if (INIT_OK) {
        return true;
    }
    return false;
}