    /*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifdef LIBASP

#include "ASPPipeline.h"
#include <android-base/logging.h>

ASPPipeline::ASPPipeline(asp_pipeline_type_t type, struct asp_pipeline_t* pipeline) {
    this->type = type;
    this->pipeline = pipeline;
}

ASPPipeline::ASPPipeline::~ASPPipeline() {
    destroyPipeline();
}

int ASPPipeline::destroyPipeline() {
    if (pipeline == nullptr) {
        return 0;
    }

    int rc = asp_destroy_pipeline(pipeline);

    if (rc != 0) {
        LOG(ERROR) << "Failed to destroy the existing pipeline: " << rc;
    }

    pipeline = nullptr;

    return rc;
}

#endif // LIBASP