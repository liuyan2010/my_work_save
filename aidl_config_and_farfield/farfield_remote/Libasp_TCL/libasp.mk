#
# Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
# PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
#

# set SOONG_CONFIG_libasp_prebuilt_library_shared_target_product for libasp
SOONG_CONFIG_NAMESPACES += libasp_prebuilt_library_shared
SOONG_CONFIG_libasp_prebuilt_library_shared += target_product
SOONG_CONFIG_libasp_prebuilt_library_shared_target_product := $(TARGET_PRODUCT)

# set SOONG_CONFIG_libasp_target_build_variant for libasp
SOONG_CONFIG_NAMESPACES += libasp
SOONG_CONFIG_libasp += target_build_variant
ifeq ($(TARGET_BUILD_VARIANT),userdebug)
SOONG_CONFIG_libasp_target_build_variant := userdebug
else
SOONG_CONFIG_libasp_target_build_variant := user
endif

# copy required files to etc for libasp
ifneq ($(ASP_BUILD_FROM_SOURCE),true)
SOURCE_DIR := vendor/tcl/opensource/extension/audio/amazon/Libasp_TCL/ftv/data/vendor/etc/audio-algorithms
TARGET_DIR := $(TARGET_COPY_OUT_VENDOR)/etc/audio-algorithms
FILES := $(wildcard $(SOURCE_DIR)/*)
$(foreach file,$(FILES), \
    $(eval PRODUCT_COPY_FILES += $(file):$(TARGET_DIR)/$(notdir $(file))) \
)

PRODUCT_PACKAGES += libasp

endif

