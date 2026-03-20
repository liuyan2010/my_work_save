/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "AudioAlgoServiceImpl.h"

#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

using ::aidl::amazon::hardware::aas::AudioAlgoServiceImpl;

int main() {

    LOG(INFO) << "Amazon Audio Service AIDL HAL starting...";

    signal(SIGPIPE, SIG_IGN);

    ABinderProcess_setThreadPoolMaxThreadCount(0);
    std::shared_ptr<AudioAlgoServiceImpl> audioAlgoService = ndk::SharedRefBase::make<AudioAlgoServiceImpl>();

    const std::string instance = std::string() + AudioAlgoServiceImpl::descriptor + "/default";

    binder_status_t status = AServiceManager_addService(audioAlgoService->asBinder().get(), instance.c_str());

    if (status != STATUS_OK) {
        LOG(ERROR) << "Failed to add service: " << status;
    }

    CHECK(status == STATUS_OK);

    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;  // should not reached
}
