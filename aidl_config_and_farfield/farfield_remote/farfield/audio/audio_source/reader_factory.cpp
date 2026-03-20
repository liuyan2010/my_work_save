/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "audio_reader.h"
#include "alsa_reader.h"
#include "misc_utils.h"

#undef LOG_TAG
#define LOG_TAG "audio_reader"

namespace farfield {

std::unique_ptr<AudioReader> AudioReader::Create(AudioReader::ReaderType type) {
    switch (type) {
        case AudioReader::kReaderTypeAlsa:
            ALOGI("Create ALSA reader.");
            return std::make_unique<AlsaReader>();
        default:
            ALOGE("Reader type is not supported.");
            break;
    }
    return nullptr;
}

}  // namespace farfield

