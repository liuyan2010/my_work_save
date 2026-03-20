/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#include <cutils/log.h>
#include "adpcm_codec/imaadpcm_codec.h"
#include "opus_codec/opus_codec.h"
#include "remote_audio_codec.h"
#include "single_audio_decoder.h"

SingleAudioDecoder& SingleAudioDecoder::getInstance() {
    static SingleAudioDecoder instance;
    return instance;
}

void SingleAudioDecoder::initDecoder(RemoteAudioCodecType type,
                                    int channels,
                                    int buffSize,
                                    int frameSize,
                                    int decodeSize,
                                    int sampleRate) {
    int status = 0;
    auto it = decoderMap.find(type);
    if (it == decoderMap.end() || it->second == NULL) {
        ALOGV("Decoder Not Initialized for Codec Type: %d. Initializing Now", type);
        switch(type) {
            case OPUS:
                decoder = new TOpusDecoder(channels, buffSize, frameSize, decodeSize, sampleRate);
                break;
            case IMAADPCM:
                decoder = new TImaDecoder(channels, buffSize, frameSize, decodeSize, sampleRate);
                break;
            default:
                break;
        }
        if (decoder != NULL) {
            status = decoder->DecoderInit();
            if (status != 0) {
                ALOGE("Decoder Init Failed with Status: %d for %d", status, type);
                delete decoder;
                decoder = NULL;
            }
        }
        decoderMap[type] = decoder;
    } else {
        ALOGV("Decoder Already Initialized for Codec Type: %d.", type);
        decoder = it->second;
        status = decoder->DecoderReinit();
        if (status != 0) {
            ALOGE("Decoder Reinit Failed with Status: %d for Codec Type: %d", status, type);
            delete decoder;
            decoder = NULL;
            decoderMap.erase(it);
        }
    }
}

void SingleAudioDecoder::resetDecoder() {
    if (decoder) {
        delete decoder;
        decoder = NULL;
    }
}

RemoteAudioDecoder* SingleAudioDecoder::getDecoder() {
    if (decoder == NULL) {
        ALOGE("Decoder Not Initialized! Please Check If Decoder is Initialized.");
        return NULL;
    }
    return decoder;
}