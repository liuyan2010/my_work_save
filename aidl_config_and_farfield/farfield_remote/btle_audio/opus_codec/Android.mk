#
# Copyright (c) 2015 - 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
# PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
#
LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := libopuscodecamazon
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_TAGS := optional
LOCAL_SRC_FILES := \
    opus_codec.cpp

LOCAL_C_INCLUDES += external/libopus/include
LOCAL_C_INCLUDES += $(MODULE_PATH)

LOCAL_SHARED_LIBRARIES := liblog libcutils libutils

LOCAL_CFLAGS := \
	-Wno-unused-parameter \
	-Wno-non-virtual-dtor

include $(BUILD_STATIC_LIBRARY)

include $(CLEAR_VARS)

LOCAL_MODULE := opus_test_amazon
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_TAGS := optional
LOCAL_SRC_FILES := \
    opus_test.cpp

# LOCAL_C_INCLUDES := \
#    external/libopus/include

LOCAL_C_INCLUDES += $(LOCAL_PATH)
LOCAL_C_INCLUDES += $(MODULE_PATH)
LOCAL_WHOLE_STATIC_LIBRARIES := libopuscodecamazon
LOCAL_SHARED_LIBRARIES := liblog libcutils libutils libopus

LOCAL_CFLAGS := \
	-Wno-unused-parameter \
	-Wno-non-virtual-dtor

include $(BUILD_EXECUTABLE)