
/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#ifndef SINGLE_AUDIO_DECODER_H
#define SINGLE_AUDIO_DECODER_H

#include <map>
#include "remote_audio_codec.h"

enum IOCTLCodecType {
    IOCTL_OPUS,
    IOCTL_ADPCM,
    IOCTL_MSBC,
    IOCTL_CELT,
    IOCTL_SILK,
    IOCTL_ODM
};

enum RemoteAudioCodecType {
    CODECTYPE_ERROR,
    CODECTYPE_UNKNOWN, // For Unknown Codec Type
    OPUS,
    IMAADPCM,
    ODM
};

class SingleAudioDecoder {
public:
    static SingleAudioDecoder& getInstance();
    void initDecoder(RemoteAudioCodecType type, int channels, int buffSize, int frameSize,
            int decodeSize, int sampleRate);
    void resetDecoder();
    RemoteAudioDecoder* getDecoder();

private:
    SingleAudioDecoder() = default;
    SingleAudioDecoder(SingleAudioDecoder&) = delete;
    void operator=(SingleAudioDecoder const&) = delete;
    RemoteAudioDecoder* decoder = NULL;
    std::map<RemoteAudioCodecType, RemoteAudioDecoder*> decoderMap;
};

#endif