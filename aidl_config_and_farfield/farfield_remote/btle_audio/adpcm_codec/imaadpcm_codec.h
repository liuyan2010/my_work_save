
/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#ifndef _IMA_ADPCM_DECODER_H_
#define _IMA_ADPCM_DECODER_H_
#include <memory>
#include <vector>
#include <stdint.h>
#include "remote_audio_codec.h"
class TImaDecoder : public RemoteAudioDecoder {
public:
    TImaDecoder(int channels, int buffSize, int frameSize, int decodedSize, int sampleRate);
    ~TImaDecoder() noexcept override;
    int Decode(const unsigned char * pIn, int sizeIn, int16_t * pcm, int maxSize) override;
    int DecoderInit() override;
    int DecoderReinit() override;
    int DecoderDeinit() override;
    bool InitDecoderDone();
private:
    static const int MIN_SAMPLE = -0x8000;
    static const int MAX_SAMPLE = 0x7fff;
    static const int DECODE_MAX_STEP_INDEX = 88;
    static const int DECODE_SIGN = 8;
    static const int DECODE_SHIFT = 2;
    static const int DECODE_MASK = ~0;
    int DECODE_LAST_OUTPUT;
    int DECODE_STEP_INDEX;
    int DECODE_ERRORS;
    static const std::vector<int> DECODE_STEPS;
    static const std::vector<int> DECODE_CHANGES;
    int RawDecode(int code);
};
#endif