/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#ifndef REMOTE_AUDIO_CODEC_H
#define REMOTE_AUDIO_CODEC_H

#include <memory>
#include <vector>
#include <sys/types.h>

class RemoteAudioDecoder {
public:
    RemoteAudioDecoder() {
        BUFF_SIZE = 0;
        FRAME_SIZE = 0;
        DECODED_SIZE = 0;
        SAMPLE_RATE = 0;
        CHANNELS = 1;
    }
    RemoteAudioDecoder(int channels, int buffSize, int frameSize, int decodedSize, int sampleRate)
        : CHANNELS(channels), BUFF_SIZE(buffSize), FRAME_SIZE(frameSize),
        DECODED_SIZE(decodedSize), SAMPLE_RATE(sampleRate), INIT_OK(false){}
    virtual ~RemoteAudioDecoder() = default;
    virtual int Decode(const unsigned char * pIn, int sizeIn, int16_t * pcm, int maxSize) = 0;
    virtual int DecoderInit() = 0;
    virtual int DecoderReinit() = 0;
    virtual int DecoderDeinit() = 0;

protected:
    int CHANNELS;
    int BUFF_SIZE;
    int FRAME_SIZE;
    int DECODED_SIZE;
    uint32_t SAMPLE_RATE;
    bool INIT_OK;
};

#endif