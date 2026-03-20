/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "DummyClient.h"
#include <android-base/logging.h>

DummyClient::DummyClient(std::shared_ptr<IDummy> service) {
    this->service = service;
}

DummyClient::~DummyClient() {}

int DummyClient::command(int cmd_code, size_t cmd_size, const void* cmd_data, size_t* reply_size, void* reply_data) {
    if (cmd_data == nullptr) {
        return -1;
    }

    if (service == nullptr) {
        return -1;
    }

    std::vector<uint8_t> in_cmdData((uint8_t*)cmd_data, (uint8_t*)cmd_data + cmd_size);
    std::optional<std::vector<uint8_t>> out_replyData = std::nullopt;
    std::vector<uint8_t> _out_replyData;

    bool hasReplyData = (reply_data != nullptr && reply_size != nullptr);

    if (hasReplyData) {
        _out_replyData.assign((uint8_t*)reply_data, (uint8_t*)reply_data + *reply_size);
        out_replyData.emplace(_out_replyData);
    }

    int32_t rc = -1;

    ndk::ScopedAStatus status = service->command(
        (int32_t) cmd_code, in_cmdData, &out_replyData, &rc);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to send command. status: " << status.getStatus()
            << ", message: " << status.getMessage();
    } else if (hasReplyData) {
        *reply_size = out_replyData.value().size();
        memcpy(reply_data, out_replyData.value().data(), *reply_size);
    }

    return rc;
}

int DummyClient::process(const void* in_buf, uint32_t in_bytes, size_t* in_sample_count, void* out_buf, uint32_t* out_bytes,
    size_t* out_sample_count, int delay_ns, struct timespec time_stamp) {
    if (in_buf == nullptr || in_sample_count == nullptr || out_sample_count == nullptr) {
        return -1;
    }

    if (service == nullptr) {
        return -1;
    }

    uint8_t* _in_buf = (uint8_t*) in_buf;
    std::vector<uint8_t> in_in_buf(_in_buf, _in_buf + in_bytes);
    int64_t in_in_sample_count = (int64_t) *in_sample_count;

    std::optional<std::vector<uint8_t>> out_out_buf = std::nullopt;
    std::vector<uint8_t> _out_out_buf;
    bool hasOutBuf = out_buf != nullptr && out_bytes != nullptr;

    if (hasOutBuf) {
        _out_out_buf.assign((uint8_t*)out_buf, (uint8_t*)out_buf + *out_bytes);
        out_out_buf.emplace(_out_out_buf);
    }

    int64_t out_out_sample_count = (int64_t) *out_sample_count;
    TimeSpec in_time_stamp;
    in_time_stamp.tv_sec = time_stamp.tv_sec;
    in_time_stamp.tv_nsec = time_stamp.tv_nsec;
    int _aidl_return = -1;

    ndk::ScopedAStatus status = service->process(
        in_in_buf, in_in_sample_count, &out_out_buf, out_out_sample_count,
        (int32_t) delay_ns, in_time_stamp, &_aidl_return);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to process. status: " << status.getStatus()
            << ", message: " << status.getMessage();
    } else if (hasOutBuf) {
        memcpy(out_buf, out_out_buf.value().data(), out_out_buf.value().size());
    }

    return _aidl_return;
}
