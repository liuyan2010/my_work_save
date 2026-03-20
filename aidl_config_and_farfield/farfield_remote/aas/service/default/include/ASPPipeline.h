/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#ifdef LIBASP

#include <asp.h>

class ASPPipeline {
public:

    ASPPipeline(asp_pipeline_type_t type, struct asp_pipeline_t* pipeline);
    ~ASPPipeline();

    int destroyPipeline();

    asp_pipeline_type_t type;
    struct asp_pipeline_t* pipeline;

};

#endif // LIBASP