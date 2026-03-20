#
# Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
# PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
#
LOCAL_PATH := $(call my-dir)

sub_modules:=$(call all-subdir-makefiles)

include $(CLEAR_VARS)

LOCAL_MODULE := libadpcmcodecamazon
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_TAGS := optional
LOCAL_SRC_FILES := \
    imaadpcm_codec.cpp

LOCAL_C_INCLUDES += $(LOCAL_PATH)
LOCAL_C_INCLUDES += $(MODULE_PATH)

LOCAL_SHARED_LIBRARIES := liblog libcutils libutils

LOCAL_CFLAGS := \
    -Wno-unused-parameter \
    -Wno-non-virtual-dtor \
    -g

include $(BUILD_STATIC_LIBRARY)

include $(CLEAR_VARS)

LOCAL_MODULE := imaadpcm_test_amazon
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_TAGS := optional
LOCAL_SRC_FILES := \
    imaadpcm_test.cpp

LOCAL_C_INCLUDES += $(LOCAL_PATH)
LOCAL_C_INCLUDES += $(MODULE_PATH)
LOCAL_WHOLE_STATIC_LIBRARIES := libadpcmcodecamazon
LOCAL_SHARED_LIBRARIES := liblog libcutils libutils


LOCAL_CFLAGS := \
    -Wno-unused-parameter \
    -Wno-non-virtual-dtor

include $(BUILD_EXECUTABLE)

include $(sub_modules)