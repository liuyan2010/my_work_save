/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "DummyImpl.h"

#include <android-base/logging.h>

::ndk::ScopedAStatus DummyImpl::command(int32_t in_cmdCode, const std::vector<uint8_t>& in_cmdData,
    std::optional<std::vector<uint8_t>>* out_replyData, int32_t* _aidl_return) {
    LOG(DEBUG) << "DummyImpl::command";
    (void) in_cmdCode;
    (void) in_cmdData;
    (void) out_replyData;
    *_aidl_return = 0;

    return ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus DummyImpl::process(const std::vector<uint8_t>& in_in_buf, int64_t in_in_sample_count,
    std::optional<std::vector<uint8_t>>* out_out_buf, int64_t out_out_sample_count,
    int32_t in_delay_ns, const TimeSpec& in_time_stamp, int32_t* _aidl_return) {
    LOG(DEBUG) << "DummyImpl::process";
    (void) in_in_buf;
    (void) in_in_sample_count;
    (void) out_out_buf;
    (void) out_out_sample_count;
    (void) in_delay_ns;
    (void) in_time_stamp;
    *_aidl_return = 0;

    return ndk::ScopedAStatus::ok();
}
