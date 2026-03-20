#
# Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
# PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
#

PRODUCT_PACKAGES += \
    amazon.hardware.starboard-service \
    amazon.audio.btle.default \
    amazon.btle_audio_hal_test

BOARD_VENDOR_SEPOLICY_DIRS += vendor/amazon/firetv_apk_bundle_reference_implementation/starboard/sepolicy

DEVICE_PRODUCT_COMPATIBILITY_MATRIX_FILE += vendor/amazon/firetv_apk_bundle_reference_implementation/compatibility_matrix_reference_implementations.xml
