/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifndef DUMMYCLIENT_H
#define DUMMYCLIENT_H

#include <aidl/amazon/hardware/aas/BnDummy.h>

using namespace ::aidl::amazon::hardware::aas;

class DummyClient {
public:
    DummyClient(std::shared_ptr<IDummy> service);
    ~DummyClient();

    int command(int cmd_code, size_t cmd_size, const void* cmd_data, size_t* reply_size, void* reply_data);
    int process(const void* in_buf, uint32_t in_bytes, size_t* in_sample_count, void* out_buf, uint32_t* out_bytes,
        size_t* out_sample_count, int delay_ns, struct timespec time_stamp);

private:
    std::shared_ptr<IDummy> service;

};

#endif // DUMMYCLIENT_H
