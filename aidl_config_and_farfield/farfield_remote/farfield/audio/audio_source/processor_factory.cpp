/*
 * Copyright (c) 2023 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "audio_processor.h"
#include "dsp_processor.h"
#include "dspless_processor.h"
#include "misc_utils.h"

#undef LOG_TAG
#define LOG_TAG "audio_processor"

namespace farfield {

std::unique_ptr<AudioProcessor> AudioProcessor::Create(AudioProcessor::ProcessorType type) {
    switch (type) {
        case AudioProcessor::kProcessorTypeDspless:
            ALOGI("Create Dspless processor.");
            return std::make_unique<DsplessProcessor>();
        case AudioProcessor::kProcessorTypeDsp:
            ALOGI("Create Dsp processor.");
            return std::make_unique<DspProcessor>();
        default:
            ALOGE("The processor is not supported!");
            break;
    }
    return nullptr;
}

}  // namespace farfield
