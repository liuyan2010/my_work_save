/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#include <aidl/amazon/hardware/aas/AudioAlgoModuleType.h>

using namespace aidl::amazon::hardware::aas;

class AudioAlgoModule {
public:
    virtual ~AudioAlgoModule() {};
    AudioAlgoModuleType getType();

protected:
    AudioAlgoModuleType type;

};
