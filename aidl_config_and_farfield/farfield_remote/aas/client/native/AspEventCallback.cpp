/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "AspEventCallback.h"

#include <android-base/logging.h>
#include <android/binder_manager.h>

using namespace aidl::amazon::hardware::aas;

::ndk::ScopedAStatus AspEventCallback::onCallback(int32_t in_what, const std::vector<uint8_t>& in_arg) {

    LOG(INFO) << "onCallback called";

    LOG(INFO) << "AspEventCallback: in_what: " << in_what;
    LOG(INFO) << "in_arg size: " << in_arg.size();

    return ::ndk::ScopedAStatus::ok();
}
