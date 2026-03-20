# Copyright (C) 2011 The Android Open Source Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

#
# Portions of this file are copyright 2018 - 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
# PORTIONS OF THIS FILE ARE AMAZON PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
# Amazon modifications are indicated by [Metatag(*) comments].
#

LOCAL_PATH := $(call my-dir)

sub_modules:=$(call all-subdir-makefiles)


include $(CLEAR_VARS)
MODULE_PATH := $(LOCAL_PATH)
LOCAL_MODULE := audio.btle.default
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_HEADER_LIBRARIES := fosexports_headers
LOCAL_SRC_FILES := \
    single_audio_decoder.cpp \
    audio_remote_hal.cpp \
    ftv_odm_remote_audio.cpp \
    amazon_log.c
LOCAL_WHOLE_STATIC_LIBRARIES := libopuscodecamazon libadpcmcodecamazon libopus
LOCAL_SHARED_LIBRARIES := liblog libcutils libutils
ifdef FOS_LE_VOICE_DATA_QUALIFIER_BLUETOOTH_DEF
LOCAL_SRC_FILES += voice_data_qualifier.cpp
LOCAL_SHARED_LIBRARIES += libwebrtc_audio_preprocessing
endif
LOCAL_STATIC_LIBRARIES := libmedia_helper
LOCAL_MODULE_TAGS := optional
LOCAL_CFLAGS := -Wno-unused-parameter
LOCAL_C_INCLUDES += hardware/libhardware/include
LOCAL_C_INCLUDES += hardware/libhardware_legacy/include
LOCAL_C_INCLUDES += frameworks/av/include
LOCAL_C_INCLUDES += system/media/audio/include
LOCAL_C_INCLUDES += vendor/amazon/audio/libs/amazon_remotes
LOCAL_C_INCLUDES += external/webrtc
LOCAL_C_INCLUDES += $(LOCAL_PATH)

include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)

LOCAL_MODULE := amazon.btle_audio_hal_test
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_TAGS := optional
LOCAL_SRC_FILES := \
    audio_remote_test.cpp

LOCAL_C_INCLUDES += hardware/libhardware/include
LOCAL_C_INCLUDES += hardware/libhardware_legacy/include
LOCAL_C_INCLUDES += system/media/audio/include

LOCAL_SHARED_LIBRARIES := libcutils libutils libhardware

LOCAL_CFLAGS := -Wno-unused-parameter

include $(BUILD_EXECUTABLE)

include $(sub_modules)