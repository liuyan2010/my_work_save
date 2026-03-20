/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "AudioAlgoModule.h"

aidl::amazon::hardware::aas::AudioAlgoModuleType AudioAlgoModule::getType() {
    return type;
}
