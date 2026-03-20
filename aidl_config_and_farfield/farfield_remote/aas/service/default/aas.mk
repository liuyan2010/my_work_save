#
# Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
# PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
#

# define SOONG_CONFIG_aas_have_libasp for amazon.hardware.aas-service to enable libasp automatically
LIBASP_HEADER_EXISTS := $(wildcard vendor/tcl/opensource/extension/audio/amazon/Libasp_TCL/ftv/include/asp/asp.h)
LIBASP_MK_EXISTS := $(wildcard vendor/tcl/opensource/extension/audio/amazon/Libasp_TCL/libasp.mk)

SOONG_CONFIG_NAMESPACES += aas
SOONG_CONFIG_aas += have_libasp
SOONG_CONFIG_aas += board_device_type
SOONG_CONFIG_aas_have_libasp := $(if $(and $(LIBASP_HEADER_EXISTS), $(LIBASP_MK_EXISTS)),true,false)
SOONG_CONFIG_aas_board_device_type := $(AAS_BOARD_DEVICE_TYPE)

ifeq ($(SOONG_CONFIG_aas_have_libasp), true)
include vendor/tcl/opensource/extension/audio/amazon/Libasp_TCL/libasp.mk
endif

SOONG_CONFIG_aas += have_dolby
SOONG_CONFIG_aas_have_dolby := $(if $(AAS_DOLBY_ENABLE),true,false)

# Amazon Audio Service
PRODUCT_PACKAGES += \
	amazon.hardware.aas \
	amazon.hardware.aas-service \
	amazon.hardware.aas-client \

ifneq (,$(filter $(TARGET_BUILD_VARIANT),eng userdebug))
    PRODUCT_PACKAGES += test_capture
endif
