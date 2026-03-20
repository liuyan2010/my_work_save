/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#include "AudioAlgoModule.h"
#include <aidl/amazon/hardware/aas/BnDummy.h>

using namespace ::aidl::amazon::hardware::aas;

class DummyImpl : public AudioAlgoModule, public BnDummy {
public:
    DummyImpl() {};
    ~DummyImpl() {};

    ::ndk::ScopedAStatus command(int32_t in_cmdCode, const std::vector<uint8_t>& in_cmdData,
        std::optional<std::vector<uint8_t>>* out_replyData, int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus process(const std::vector<uint8_t>& in_in_buf, int64_t in_in_sample_count,
        std::optional<std::vector<uint8_t>>* out_out_buf, int64_t out_out_sample_count,
        int32_t in_delay_ns, const TimeSpec& in_time_stamp, int32_t* _aidl_return) override;

private:
};
