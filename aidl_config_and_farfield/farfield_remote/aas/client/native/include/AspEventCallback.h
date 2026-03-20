/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifndef ASPEVENTCALLBACK_H
#define ASPEVENTCALLBACK_H

#include <aidl/amazon/hardware/aas/BnAspEventCallback.h>

class AspEventCallback : public aidl::amazon::hardware::aas::BnAspEventCallback {
    public:

    virtual ::ndk::ScopedAStatus onCallback(int32_t in_what, const std::vector<uint8_t>& in_arg);

};

#endif // ASPEVENTCALLBACK_H
