/*
 * Copyright (c) 2017 - 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#ifndef _OPUS_CODEC_H_
#define _OPUS_CODEC_H_

#include <opus.h>
#include <stdint.h>
#include <memory>
#include "remote_audio_codec.h"

class TOpusDecoder : public RemoteAudioDecoder {
public:
    TOpusDecoder(int channels, int buffSize, int frameSize, int decodedSize, int sampleRate);
    ~TOpusDecoder() noexcept override;
    int Decode(const unsigned char * pIn, int sizeIn, int16_t * pcm, int maxSize) override;
    int DecoderInit() override;
    int DecoderReinit() override;
    int DecoderDeinit() override;
    bool InitDecoderDone();

public:
    bool INIT_OK;
    std::unique_ptr<OpusDecoder, void(*)(OpusDecoder*)> OPUS_DECODER;
};

#endif