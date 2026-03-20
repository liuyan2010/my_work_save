TINYALSA_MASTER_PATH := vendor/mediatek/tv/external/tinyalsa-master/include
TINYALSA_HEADER_EXISTS := $(wildcard $(TINYALSA_MASTER_PATH)/tinyalsa/asoundlib.h)

SOONG_CONFIG_NAMESPACES += ffaudio
SOONG_CONFIG_ffaudio += tinyalsa_flavor
SOONG_CONFIG_ffaudio_tinyalsa_flavor := libtinyalsa_master

ifeq ($(strip $(TINYALSA_HEADER_EXISTS)),)
SOONG_CONFIG_ffaudio_tinyalsa_flavor := libtinyalsa
else
SOONG_CONFIG_ffaudio_tinyalsa_flavor := libtinyalsa_master
endif

PRODUCT_PACKAGES += libffaudiosource
