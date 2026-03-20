/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#ifdef LIBASP
#include <asp.h>
#include <aidl/amazon/hardware/aas/TimeSpec.h>
#include <aidl/amazon/hardware/aas/IAspEventCallback.h>
#include <list>

#include "AudioAlgoModule.h"
#include "ASPPipeline.h"

using namespace ::aidl::amazon::hardware::aas;

class ASPModule : public AudioAlgoModule {
public:

    ASPModule();
    ~ASPModule();

    ASPPipeline* get_asp_pipeline(int64_t pipelineHandler);

    int64_t create_pipeline(asp_pipeline_type_t type,
        asp_audio_format_t in_format, unsigned int in_channels, unsigned int in_sample_rate,
        asp_audio_format_t out_format, unsigned int out_channels, unsigned int out_sample_rate);

    int destroy_pipeline(int64_t pipelineHandler);

    int destroy_all_pipeline();

    int process(int64_t pipelineHandler,
        const void* in_buf, size_t* in_sample_count,
        void* out_buf, size_t* out_sample_count,
        int delay_ns, struct timespec time_stamp);

    int set_device(int64_t pipelineHandler, asp_devices_t devices);

    int set_ext_ref_sync_status(int64_t pipelineHandler, asp_ref_sync_status_t sync_status);

    int command(int64_t pipelineHandler,
        int cmd_code, size_t cmd_size, const void* cmd_data,
        size_t* reply_size, void* reply_data);

protected:
    std::mutex module_mutex_;
    std::list<std::shared_ptr<ASPPipeline>> pipelineList;

};

#endif // LIBASP
