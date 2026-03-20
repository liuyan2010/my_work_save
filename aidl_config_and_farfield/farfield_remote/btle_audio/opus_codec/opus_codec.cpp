/*
 * Copyright (c) 2017 - 2025 Amazon.com, Inc. or its affiliates.
 *
 * All Rights Reserved.
 *
 * PROPRIETARY/CONFIDENTIAL
 *
 * Use is subject to license terms.
 */
#define LOG_MODULE "OPUS_CODEC"
#include <cutils/log.h>
#include <cstdlib>
#include "opus_codec.h"

TOpusDecoder::TOpusDecoder(int channels, int buffSize, int frameSize, int decodedSize, int sampleRate)
    : RemoteAudioDecoder(channels, buffSize, frameSize, decodedSize, sampleRate)
    , OPUS_DECODER(nullptr, opus_decoder_destroy) {
}

TOpusDecoder::~TOpusDecoder() {
    DecoderDeinit();
}
int TOpusDecoder::DecoderInit(){
    int status;
    OPUS_DECODER.reset(opus_decoder_create(SAMPLE_RATE, CHANNELS, &status));
    if(status != OPUS_OK) {
        ALOGE(LOG_MODULE" : OpusDecoder"", reason=OpusCreateFailed,error=%s",
                opus_strerror(status));
        INIT_OK = false;
        return status;
    }
    ALOGD(LOG_MODULE" : OpusDecoder"", reason=OpusCreateSuccess");
    INIT_OK = true;
    return status;
}
int TOpusDecoder::DecoderDeinit() {
    if(OPUS_DECODER) {
        ALOGD(LOG_MODULE" : OpusDecoder"", reason=OpusDecoderDeinit");
        OPUS_DECODER.reset();
        INIT_OK = false;
    }
    return 0;
}
int TOpusDecoder::Decode(const unsigned char * pIn, int sizeIn, int16_t * pcm, int maxSize) {
    if(!OPUS_DECODER) {
        ALOGE(LOG_MODULE" : OpusDecode"", reason=OpusDecoderNotInit");
        this->DecoderDeinit();
        return -1;
    }
    int decoded = opus_decode(OPUS_DECODER.get(), pIn, sizeIn, pcm, maxSize, 0);
    if(decoded < 0) {
        ALOGE(LOG_MODULE " : OpusDecode" ", reason=OpusDecodeFailed,error=%s",
                opus_strerror(decoded));
        return decoded;
    }
    ALOGD(LOG_MODULE" : OpusDecode"", reason=OpusDecodeSuccess");
    return decoded * sizeof(int16_t);
}
int TOpusDecoder::DecoderReinit() {
    int status = -1;
    if(INIT_OK) {
        status = opus_decoder_init(OPUS_DECODER.get(), SAMPLE_RATE, CHANNELS);
        if(status != OPUS_OK) {
            ALOGE(LOG_MODULE "reInit" ", reason=%s", opus_strerror(status));
        }
    } else {
        ALOGW(LOG_MODULE "reInit" ", REASON=DECODER IS NOT INIT YET. PLEASE INIT DECODER FIRST.");
    }
    return status;
}
bool TOpusDecoder::InitDecoderDone() {
    return INIT_OK && OPUS_DECODER != nullptr;
}