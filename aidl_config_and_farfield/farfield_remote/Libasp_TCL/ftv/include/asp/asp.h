/* Copyright 2016-2025 Amazon.com, Inc. or its affiliates. All Rights Reserved. */

#ifndef AMAZON_ASP_INCLUDE_ASP_H
#define AMAZON_ASP_INCLUDE_ASP_H

/*****************************************
 *
 * Audio Signal Processing API
 *
 *****************************************/

// clang-aponqdippmnrlb6hqhu2244f6aeyui37m off
#include <stddef.h>
#include <stdint.h>
#include <sys/time.h>
#include <errno.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Audio a7kzcvx4poxudoyoxxatjqv277eptzer2 processing pipeline types
 */
typedef enum {
  ASP_PIPELINE_TYPE_INVALID = -1,
  ASP_PIPELINE_TYPE_ASR = 0,     // 0 voice recognition path (abqsymo6cqqnvt7p62f6oixrvr6h44ltu + BF)
  ASP_PIPELINE_TYPE_VOICE,       // 1 voice communication path (abqsymo6cqqnvt7p62f6oixrvr6h44ltu)
  ASP_PIPELINE_TYPE_MIC,         // 2 microphone path
  ASP_PIPELINE_TYPE_SPEAKER,     // 3 speaker path (EQ)
  ASP_PIPELINE_TYPE_A2DP,        // 4 A2DP reference a7kzcvx4poxudoyoxxatjqv277eptzer2 path (Pass Through)
  ASP_PIPELINE_TYPE_HDMI,        // 5 HDMI path
  ASP_PIPELINE_TYPE_SWWREF,      // 6 Secondary wakeword reference
  ASP_PIPELINE_TYPE_ERB,         // 7 for data a4i4ixy5ama7s43ciysf2vle3obkmgw3i purpose at ERB
  ASP_PIPELINE_TYPE_COMPOSITE,   // 8 a4i4ixy5ama7s43ciysf2vle3obkmgw3i composite data pack from DSP
  ASP_PIPELINE_TYPE_ASR_CUSTOM,  // 9 Multi-a5vqpbl2in3ccrrax7aaerxsenmy4gstj processed audio data. n-a5vqpbl2in3ccrrax7aaerxsenmy4gstj abqsymo6cqqnvt7p62f6oixrvr6h44ltu outputs (optional mono ASR out)
  ASP_PIPELINE_TYPE_LINE_IN,     // 10 ahwqkfmkou3jxm33lzkiv2pmmgjynukyg-in path
  ASP_PIPELINE_TYPE_INTERLEAVED_P, // 11 for production afno2kiqrv4stmhfy7zkweee3dog4ztu7 interleave a4i4ixy5ama7s43ciysf2vle3obkmgw3i
  ASP_PIPELINE_TYPE_LINE_OUT,     // 12 ahwqkfmkou3jxm33lzkiv2pmmgjynukyg-out path
  ASP_PIPELINE_TYPE_TAP_DETECT,   // 13 Tap detect
  ASP_PIPELINE_TYPE_RAD,          // 14 Room Adaptation
  ASP_PIPELINE_TYPE_DATA_COLLECT, // 15 data collection afno2kiqrv4stmhfy7zkweee3dog4ztu7 a4i4ixy5ama7s43ciysf2vle3obkmgw3i for DSP based ASR
  ASP_PIPELINE_TYPE_TIME_STAMP,   // 16 mpaf ar3cy442l7goczyhzltpl23iihmedlqer on SOC to get the DA data
  ASP_PIPELINE_TYPE_FHT_SSL,      // 17 Flexible Home Theater Sound Source Localization
  ASP_PIPELINE_TYPE_VOICE_PASSTHROUGH, //18 create voice pipeline with passthrough afno2kiqrv4stmhfy7zkweee3dog4ztu7
  ASP_PIPELINE_TYPE_USPD_BASEBAND,// 19 ultrasound baseband path
  ASP_PIPELINE_TYPE_VOICE_PLAYBACK, //20 Voice aqpdnaxughgae6mkifctcgoxk4cfl67ii path (For concurrent Media + Voice)
  ASP_PIPELINE_TYPE_MEDIA_PLAYBACK, //21 Media aqpdnaxughgae6mkifctcgoxk4cfl67ii path (For concurrent Media + Voice)
  ASP_PIPELINE_TYPE_UED,          //22 User Engagement aj2uyokefs7lvp4vab735j5glvm2e6ucr path
  ASP_PIPELINE_TYPE_VENDOR_PLAYBACK, //23 playback pipeline for integration in DAP or 3P algos
  ASP_PIPELINE_TYPE_RAW_INPUT,    // 24 Raw input path
  ASP_PIPELINE_TYPE_DEBUG,        // 25 Debug path
  ASP_PIPELINE_TYPE_USF,          // 26 USF path
  ASP_PIPELINE_TYPE_ONETIME_RAD,  // 27 OneTime Room Adaptation
  ASP_PIPELINE_TYPE_QUANTUM_SPEAKER, // 28 Quantum speaker
  ASP_PIPELINE_TYPE_COUNT,
} asp_pipeline_type_t;

typedef enum {
  ASP_STATUS_OK = 0,
  ASP_STATUS_INVALID_VALUE = -EINVAL,
  ASP_STATUS_PERMISSION_DENIED = -EACCES,
  ASP_STATUS_NOT_INITIALIZED = -EPERM,
  ASP_STATUS_NO_DATA = -ENODATA,
  ASP_STATUS_TRY_AGAIN = -EAGAIN,
  ASP_STATUS_NO_MEM = -ENOMEM,
  ASP_STATUS_NOT_IMPLEMENTED = -ENOSYS,
  ASP_STATUS_NAME_TOO_LONG = -ENAMETOOLONG,
  ASP_STATUS_COMPONENT_BUSY = -EBUSY,
  ASP_STATUS_EXIST = -EEXIST,
  ASP_STATUS_UNKNOWN_ERROR = -200,
} asp_status_t;

/**
 * reference a7kzcvx4poxudoyoxxatjqv277eptzer2 status
 */
typedef enum {
  REF_ERROR,             // we cannot synchronize, afpgfyxexsxzdpn4lbzshxpjyi4p6dqbt etc. abp7zy23c4vp4wlswhzbxjrv27dbvlhmj a7kzcvx4poxudoyoxxatjqv277eptzer2 is silence
  REF_SILENCE,           // nothing is played, abp7zy23c4vp4wlswhzbxjrv27dbvlhmj a7kzcvx4poxudoyoxxatjqv277eptzer2 is silence
  REF_OK,                // synchronized
  REF_DISCONTINUITY      // OK, but we dropped or added samples in abp7zy23c4vp4wlswhzbxjrv27dbvlhmj buffer i.e. resynchronized.
} asp_ref_sync_status_t;

/**
 * a6lv4orohgzce2sw66htpxgjbawl6wooo In at5rkqg5vxl3gugv44hx5sgs7e6zyjxtr apw2yoikzf42hm4oijf66m2rwgsd66xeu for LineIn Metrics collection
 */

/**
 * ahwqkfmkou3jxm33lzkiv2pmmgjynukyg input activity aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
 */
typedef enum {
  ASP_LINE_INPUT_NONE       = -1, // Only for reporting ahwqkfmkou3jxm33lzkiv2pmmgjynukyg in aponqdippmnrlb6hqhu2244f6aeyui37m changes
  ASP_LINE_INPUT_INACTIVE   = 0,
  ASP_LINE_INPUT_ACTIVE     = 1
} asp_line_input_status_t;

/**
 * ahwqkfmkou3jxm33lzkiv2pmmgjynukyg input type
 */
typedef enum {
  ASP_LINE_IN_TYPE_NONE     = 0,
  ASP_LINE_IN_TYPE_AUX      = 1,
  ASP_LINE_IN_TYPE_SPDIF    = 2,
  ASP_LINE_IN_TYPE_COAX     = 3,
  ASP_LINE_IN_TYPE_RCA      = 4,
  ASP_LINE_IN_TYPE_MAX      = 5
} asp_line_in_type_t;

/**
 * ahwqkfmkou3jxm33lzkiv2pmmgjynukyg input aqsrpn7wypj555q3bmtozigd7wd2zeaj7
 */
typedef enum {
  ASP_LINE_IN_FORMAT_NONE         = 0,
  ASP_LINE_IN_FORMAT_LINEAR_PCM   = 1,
  ASP_LINE_IN_FORMAT_COMPRESSED   = 2,
  ASP_LINE_IN_FORMAT_ANALOG       = 3,
  ASP_LINE_IN_FORMAT_MAX          = 4
} asp_line_in_format_supported_t;

/**
 * Payload has type, aponqdippmnrlb6hqhu2244f6aeyui37m and aqccy4gyudhg5qoszi3x3c2yngrdc2yfq aq7ll6b2myj45tvi3auzd6ukkbwr2qksm for capturing LineIn metrics
 */
typedef struct {
  asp_line_in_type_t type;
  asp_line_in_format_supported_t aponqdippmnrlb6hqhu2244f6aeyui37m;
  asp_line_input_status_t aqccy4gyudhg5qoszi3x3c2yngrdc2yfq;
} asp_metrics_line_in_status_t;

/**
 * ahixzoexxmnqsnda2kmjoaqa5q4fe6hpv status
 */
typedef enum {
  LPMSD_HOLD_WL_AND_RESUME = 0,
  LPMSD_RELEASE_WL_AND_PAUSE = 1,
  LPMSD_HOLD_WL = 2,
  LPMSD_RELEASE_WL = 3,
} asp_tap_lpmsd_status_t;

/**
 * Tap detection aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
 */
typedef enum {
  SINGLE_TAP_DETECTION = 1,
  DOUBLE_TAP_DETECTION = 2
} asp_tap_detection_status_t;

typedef struct asp_info {
   double awuggohjylhgifqeu4ztbg5pqkb6itobf;            // Root-Mean-Square
   void* secondary_erb_buffer;  // input buffer address to read secondary erb data
   size_t secondary_erb_buffer_size;  // input buffer size in bytes to read secondary erb data
   size_t secondary_erb_buffer_read_size;  // number of bytes read from secondary erb buffer
} asp_info_t;

/**
 * WHA cluster type
 */
typedef enum {
  ASP_WHA_SINGLETON = 0,
  ASP_WHA_BONDED_CLUSTER = 1,
  ASP_WHA_CLASSIC_CLUSTER = 2
} asp_wha_cluster_info_t;

typedef enum {
  ERB_MATCHING_TYPE_INVALID = -1,
  ERB_MATCHING_TYPE_NONE = 0,
  ERB_MATCHING_TYPE_AMAZON = 1,
  ERB_MATCHING_TYPE_EXTERNAL = 2
} erb_matching_type_t;

typedef enum {
  ASP_LITTLE_ENDIAN = 0,
  ASP_BIG_ENDIAN = 1
} asp_endianness_t;

typedef enum {
  ASP_NO_BYPASS   = 0,    // no apx44tnhbiyrhcjul2qykmvfps65crs5d, avclbg5czeg5nkegbaqmtczapmzpbeclb normally
  ASP_HALF_BYPASS = 1,    // don't call avclbg5czeg5nkegbaqmtczapmzpbeclb() and don't copy data in to data out
  ASP_FULL_BYPASS = 2     // don't call avclbg5czeg5nkegbaqmtczapmzpbeclb() and copy data in to data out
} asp_bypass_type_t;

/**
 * Tap detection Metrics
 */
#define TAP_DETECTION_NUM_OF_STATUS 2

/**
 * Audio stream Type
 */
#define ASP_AUDIO_STREAM_TYPE_NONE (0)
#define ASP_AUDIO_STREAM_TYPE_MUSIC (0x1 << 0)
#define ASP_AUDIO_STREAM_TYPE_TTS (0x1 << 1)
#define ASP_AUDIO_STREAM_TYPE_VOIP (0x1 << 2)
#define ASP_AUDIO_STREAM_TYPE_ALARM (0x1 << 3)
#define ASP_AUDIO_STREAM_TYPE_FLASH_BRIEFING (0x1 << 4)

#define IS_MUSIC_STREAM_TYPE(input) ((input)&ASP_AUDIO_STREAM_TYPE_MUSIC)
#define IS_TTS_STREAM_TYPE(input) ((input)&ASP_AUDIO_STREAM_TYPE_TTS)
#define IS_VOIP_STREAM_TYPE(input) ((input)&ASP_AUDIO_STREAM_TYPE_VOIP)
#define IS_ALARM_STREAM_TYPE(input) ((input)&ASP_AUDIO_STREAM_TYPE_ALARM)
#define IS_FLASH_BRIEFING_TYPE(input) \
  ((input)&ASP_AUDIO_STREAM_TYPE_FLASH_BRIEFING)

#if defined(ANDROID)

#include <system/audio.h>

/**
 * Audio aqsrpn7wypj555q3bmtozigd7wd2zeaj7
 */
#define ASP_AUDIO_FORMAT_INVALID    AUDIO_FORMAT_INVALID
#define ASP_AUDIO_PCM_16_BIT        AUDIO_FORMAT_PCM_16_BIT
#define ASP_AUDIO_PCM_8_BIT         AUDIO_FORMAT_PCM_8_BIT
#define ASP_AUDIO_PCM_32_BIT        AUDIO_FORMAT_PCM_32_BIT
#define ASP_AUDIO_PCM_8_24_BIT      AUDIO_FORMAT_PCM_8_24_BIT
#define ASP_AUDIO_PCM_24_BIT_PACKED AUDIO_FORMAT_PCM_24_BIT_PACKED
#define ASP_AUDIO_PCM_FLOAT         AUDIO_FORMAT_PCM_FLOAT

typedef audio_format_t asp_audio_format_t;

/**
 * Input and output ag5jqmhra3saz7cgl6yhzdwyxgvi2v4lp
 */
#define ASP_DEVICE_BIT_IN                        AUDIO_DEVICE_BIT_IN
#define ASP_DEVICE_NONE                          AUDIO_DEVICE_NONE
#define ASP_DEVICE_OUT_SPEAKER                   AUDIO_DEVICE_OUT_SPEAKER
#define ASP_DEVICE_OUT_HDMI                      AUDIO_DEVICE_OUT_HDMI
#define ASP_DEVICE_OUT_WIRED_HEADSET             AUDIO_DEVICE_OUT_WIRED_HEADSET
#define ASP_DEVICE_OUT_WIRED_HEADPHONES          AUDIO_DEVICE_OUT_WIRED_HEADPHONE
#define ASP_DEVICE_OUT_LINE                      AUDIO_DEVICE_OUT_LINE
#define ASP_DEVICE_OUT_BLUETOOTH_A2DP            AUDIO_DEVICE_OUT_BLUETOOTH_A2DP
#define ASP_DEVICE_OUT_BLUETOOTH_A2DP_HEADPHONES AUDIO_DEVICE_OUT_BLUETOOTH_A2DP_HEADPHONES
#define ASP_DEVICE_OUT_BLUETOOTH_A2DP_SPEAKER    AUDIO_DEVICE_OUT_BLUETOOTH_A2DP_SPEAKER
#define ASP_DEVICE_OUT_HDMI_ARC                  AUDIO_DEVICE_OUT_HDMI_ARC
#define ASP_DEVICE_OUT_SPDIF                     AUDIO_DEVICE_OUT_SPDIF
#define ASP_DEVICE_IN_BUILTIN_MIC       AUDIO_DEVICE_IN_BUILTIN_MIC
#define ASP_DEVICE_IN_WIRED_HEADSET     AUDIO_DEVICE_IN_WIRED_HEADSET
#define ASP_DEVICE_IN_BLUETOOTH_A2DP    AUDIO_DEVICE_IN_BLUETOOTH_A2DP
#define ASP_DEVICE_IN_AUX_LINE          AUDIO_DEVICE_IN_LINE
#define ASP_DEVICE_IN_SPDIF_LINE        AUDIO_DEVICE_IN_SPDIF

typedef audio_devices_t asp_devices_t;

//stream flags and media type
typedef enum {
  // keep in sync with system/media/audio/include/system/audio-base.h
  ASP_OUTPUT_FLAG_NONE = 0x0,
  ASP_OUTPUT_FLAG_DIRECT = 0x1,
  ASP_OUTPUT_FLAG_PRIMARY = 0x2,
  ASP_OUTPUT_FLAG_FAST = 0x4,
  ASP_OUTPUT_FLAG_DEEP_BUFFER = 0x8,
  ASP_OUTPUT_FLAG_COMPRESS_OFFLOAD = 0x10,
  ASP_OUTPUT_FLAG_NON_BLOCKING = 0x20,
  ASP_OUTPUT_FLAG_HW_AV_SYNC = 0x40,
  ASP_OUTPUT_FLAG_TTS = 0x80,
  ASP_OUTPUT_FLAG_RAW = 0x100,
  ASP_OUTPUT_FLAG_SYNC = 0x200,
  ASP_OUTPUT_FLAG_IEC958_NONAUDIO = 0x400,
  ASP_OUTPUT_FLAG_DIRECT_PCM = 0x2000,
  ASP_OUTPUT_FLAG_MMAP_NOIRQ = 0x4000,
  ASP_OUTPUT_FLAG_VOIP_RX = 0x8000,
  ASP_OUTPUT_FLAG_INCALL_MUSIC = 0x10000,
} asp_output_flags_t;

typedef enum {
  // keep in sync with system/media/audio/include/system/audio-base.h
  ASP_TRACK_USAGE_UNKNOWN = 0,
  ASP_TRACK_USAGE_MEDIA = 1,
  ASP_TRACK_USAGE_VOICE_COMMUNICATION = 2,
  ASP_TRACK_USAGE_VOICE_COMMUNICATION_SIGNALLING = 3,
  ASP_TRACK_USAGE_ALARM = 4,
  ASP_TRACK_USAGE_NOTIFICATION = 5,
  ASP_TRACK_USAGE_NOTIFICATION_TELEPHONY_RINGTONE = 6,
  ASP_TRACK_USAGE_NOTIFICATION_COMMUNICATION_REQUEST = 7,
  ASP_TRACK_USAGE_NOTIFICATION_COMMUNICATION_INSTANT = 8,
  ASP_TRACK_USAGE_NOTIFICATION_COMMUNICATION_DELAYED = 9,
  ASP_TRACK_USAGE_NOTIFICATION_EVENT = 10,
  ASP_TRACK_USAGE_ASSISTANCE_ACCESSIBILITY = 11,
  ASP_TRACK_USAGE_ASSISTANCE_NAVIGATION_GUIDANCE = 12,
  ASP_TRACK_USAGE_ASSISTANCE_SONIFICATION = 13,
  ASP_TRACK_USAGE_GAME = 14,
  ASP_TRACK_USAGE_VIRTUAL_SOURCE = 15,
  ASP_TRACK_USAGE_ASSISTANT = 16,
} asp_track_usage_t;

typedef enum {
  // keep in sync with system/media/audio/include/system/audio-base.h
  ASP_TRACK_CONTENT_TYPE_UNKNOWN = 0u,
  ASP_TRACK_CONTENT_TYPE_SPEECH = 1u,
  ASP_TRACK_CONTENT_TYPE_MUSIC = 2u,
  ASP_TRACK_CONTENT_TYPE_MOVIE = 3u,
  ASP_TRACK_CONTENT_TYPE_SONIFICATION = 4u,
} asp_track_content_type_t;

typedef struct asp_track_metadata {
  asp_track_usage_t         usage;
  asp_track_content_type_t  ajbilw6t4uvl5dikd7z7cxltweos3352c;
  float                     aoyimdczjz5mdjwxznyhvi7rq6hvmyszd;
} asp_track_metadata_t;

typedef struct asp_source_metadata {
  int                   track_count; //number of aygbiwe6pgk73bpaubfvgqo7oeh5ggpl7 in this pipeline
  asp_output_flags_t    stream_flags; //aphaylq7rv7662vwjkkygfvfbgdzxknjn flag applied on this pipeline.
  asp_track_metadata_t* track_metadata; //metadata array
} asp_source_metadata_t;

#else // ANDROID

/**
 * Audio aqsrpn7wypj555q3bmtozigd7wd2zeaj7
 */
typedef enum {
  ASP_AUDIO_FORMAT_INVALID = -1,
  ASP_AUDIO_PCM_16_BIT = 1,
  ASP_AUDIO_PCM_8_BIT,
  ASP_AUDIO_PCM_32_BIT,
  ASP_AUDIO_PCM_8_24_BIT,
  ASP_AUDIO_PCM_FLOAT,
  ASP_AUDIO_PCM_24_BIT_PACKED,
} asp_audio_format_t;

/**
 * Input and output ag5jqmhra3saz7cgl6yhzdwyxgvi2v4lp
 */
enum {
  ASP_DEVICE_BIT_IN                        = 0x80000000,

  ASP_DEVICE_NONE                          = 0x0,

  ASP_DEVICE_OUT_SPEAKER                   = 0x1,
  ASP_DEVICE_OUT_WIRED_HEADSET             = 0x2,
  ASP_DEVICE_OUT_WIRED_HEADPHONES          = 0x4,
  ASP_DEVICE_OUT_LINE                      = 0x8,
  ASP_DEVICE_OUT_BLUETOOTH_A2DP            = 0x10,
  ASP_DEVICE_OUT_BLUETOOTH_A2DP_HEADPHONES = 0x20,
  ASP_DEVICE_OUT_BLUETOOTH_A2DP_SPEAKER    = 0x40,
  ASP_DEVICE_OUT_HDMI                      = 0x400,
  ASP_DEVICE_OUT_HDMI_ARC                  = 0x40000,
  ASP_DEVICE_OUT_SPDIF                     = 0x80000,

  ASP_DEVICE_IN_BUILTIN_MIC     = ASP_DEVICE_BIT_IN | 0x1,
  ASP_DEVICE_IN_WIRED_HEADSET   = ASP_DEVICE_BIT_IN | 0x2,
  ASP_DEVICE_IN_BLUETOOTH_A2DP  = ASP_DEVICE_BIT_IN | 0x4,
};

/**
 * Combination of ASP_DEVICE_ constants
 */
typedef uint32_t asp_devices_t;

#endif // ANDROID

/**
 * ASP commands
 * The naming convension is getting a little confusing.  Please follow the guideline below in the future:
 * ASP_CMD_SET_xxx: Ask ASP to do something, and it should be done
 * ASP_CMD_GET_xxx: Get some abp5fw4soo5pxolci5ub7pzmvajghwdo5 from ASP
 */
typedef enum {
  ASP_CMD_INVALID = -1,
  ASP_CMD_NOTIFY_PLAYBACK_STATUS = 0,
  ASP_CMD_NOTIFY_TTS_STATUS,
  ASP_CMD_NOTIFY_VOLUME_ATTENUATED,
  ASP_CMD_NOTIFY_VOIP_MODE,
  ASP_CMD_NOTIFY_MIC_MUTED,
  ASP_CMD_NOTIFY_CURRENT_VOLUME,
  ASP_CMD_REQUEST_ARBITRATION_DATA,
  ASP_CMD_REQUEST_PROCESSING_DELAY,
  ASP_CMD_NOTIFY_WHA_MODE,
  ASP_CMD_NOTIFY_ALARM_STATUS,
  ASP_CMD_NOTIFY_ACTUAL_VOLUME_DB,  // 10
  ASP_CMD_NOTIFY_SPEAKER_POWER_MODE,
  ASP_CMD_NOTIFY_VOICE_MESSAGING_MODE,
  ASP_CMD_NOTIFY_MUSIC_STATUS,
  ASP_CMD_NOTIFY_ASR_STREAM_STOPPED,
  ASP_CMD_NOTIFY_ASR_STREAM_ERROR,
  ASP_CMD_NOTIFY_ARBITRATION_RESET,
  ASP_CMD_NOTIFY_ARBITRATION_CALCULATE,
  ASP_CMD_NOTIFY_EARCON_STATUS,
  ASP_CMD_SET_PARAMETERS,
  ASP_CMD_AFE_DATA_CAPTURE,  // 20
  ASP_CMD_SET_USER_EQ_INFO,
  ASP_CMD_REQUEST_ARBITRATION_JSON_LENGTH,
  ASP_CMD_REQUEST_ARBITRATION_JSON,
  ASP_CMD_NOTIFY_WHA_CLUSTER_INFO,
  ASP_CMD_SET_WHA_LOCAL_REQUEST,
  ASP_CMD_GET_WHA_LOCAL_INFO,
  ASP_CMD_RELOAD_CFG,
  ASP_CMD_ADJUST_USER_EQ_INFO,
  ASP_CMD_GET_USER_EQ_INFO,
  ASP_CMD_RESET_USER_EQ,  // 30
  ASP_CMD_NOTIFY_HALT_ASR_PROCESSING,
  ASP_CMD_REQUEST_ERLE_WW_SUPPRESSION,
  ASP_CMD_REQUEST_SYNCFRAME,
  ASP_CMD_REQUEST_AUDIMATON_LATENCY,
  ASP_CMD_SET_AUDIO_NORMALIZATION_LEVEL,
  ASP_CMD_NOTIFY_EARCON_STARTED,
  ASP_CMD_SET_CROSSOVER_CONFIG,
  ASP_CMD_SET_VOLUME_CURVE,
  ASP_CMD_SET_STEREO_BALANCE,
  ASP_CMD_SET_SUBWOOFER_RELATIVE_GAIN,  // 40
  ASP_CMD_RESET_AUDIO_CONTROLS,
  ASP_CMD_GET_AUDIO_CONTROLS_CONFIG,
  ASP_CMD_GET_STEREO_BALANCE,
  ASP_CMD_GET_SUBWOOFER_RELATIVE_GAIN,
  ASP_CMD_GET_CROSSOVER_CONFIG,
  ASP_CMD_SET_AEC_OUT_CONFIG,
  ASP_CMD_GET_RCA_IN_LEVEL,
  ASP_CMD_SET_RCA_IN_LEVEL,
  ASP_CMD_SET_DOLBY_PROFILE,
  ASP_CMD_NOTIFY_ACTUAL_PLAYBACK_ACTIVE_DEVICE,  // 50
  ASP_CMD_SET_EARCON_UUID,
  ASP_CMD_SET_BATTERY_VOLTAGE,
  ASP_CMD_SET_ALARM_STATUS_WITH_TIMESTAMP,
  ASP_CMD_SET_MUSIC_ALARM_STATUS_WITH_TIMESTAMP,
  ASP_CMD_SET_SCREEN_PRESSED_STATUS_WITH_TIMESTAMP,
  ASP_CMD_SET_BUTTON_PRESSED_STATUS_WITH_TIMESTAMP,
  ASP_CMD_SET_ACTIVE_INPUT_SOURCE,
  ASP_CMD_SET_START_CAPTURE,
  ASP_CMD_SET_STOP_CAPTURE,
  ASP_CMD_SET_START_IR_CODE_DETECTION,  // 60
  ASP_CMD_SET_ON_WAKEWORD_MODEL_CHANGED,
  ASP_CMD_SET_AUDIO_NORMALIZATION_CONFIG,
  ASP_CMD_SET_SPEECH_ENHANCEMENT_CONFIG,
  ASP_CMD_SET_UPMIXING_CONFIG,
  ASP_CMD_GET_AUDIO_NORMALIZATION_CONFIG,
  ASP_CMD_GET_SPEECH_ENHANCEMENT_CONFIG,
  ASP_CMD_GET_UPMIXING_CONFIG,
  ASP_CMD_SET_WHA_CLUSTER_INFO,
  ASP_CMD_SET_TAP_DETECTOR_STATE,
  ASP_CMD_NOTIFY_FLASH_BRIEFING_STATUS,  // 70
  ASP_CMD_NOTIFY_LINE_IN_STATUS,
  ASP_CMD_NOTIFY_SPDIF_IN_CHANNEL_CNT,
  ASP_CMD_SET_SOURCE_METADATA,
  ASP_CMD_SET_VOIP_CONFIG,
  ASP_CMD_SET_MOTION_INFO,
  ASP_CMD_SET_ULTRASOUND_MODE,
  ASP_CMD_NOTIFY_WAKEWORD_STATUS,
  ASP_CMD_NOTIFY_LOW_POWER_STATUS,
  ASP_CMD_GET_AFE_VERSION,
  ASP_CMD_GET_ULTRASOUND_MODE, // 80
  ASP_CMD_GET_ULTRASOUND_METADATA,
  ASP_CMD_SET_US_RAMP_DWN_END,
  ASP_CMD_NOTIFY_CHARGING_STATE,
  ASP_CMD_NOTIFY_DOCKING_STATE,
  ASP_CMD_NOTIFY_DEVICE_HELD_STATE,
  ASP_CMD_FORCE_LOW_POWER_MODE,
  ASP_CMD_NOTIFY_DSP_ASR_STATUS,
  ASP_CMD_NOTIFY_CONTENT_TYPE,
  ASP_CMD_SET_ULTRASOUND_PARAMETER,
  ASP_CMD_GET_ULTRASOUND_PARAMETER, // 90
  ASP_CMD_GET_AUDIO_FORMAT,
  ASP_CMD_SET_ULTRASOUND_RANGE,
  ASP_CMD_GET_ULTRASOUND_RANGE,
  ASP_CMD_SET_ULTRASOUND_SENSITIVITY,
  ASP_CMD_GET_ULTRASOUND_SENSITIVITY,
  ASP_CMD_NOTIFY_ALEXA_LED_BRIGHTNESS,
  ASP_CMD_NOTIFY_DSP_USE_MODEL,
  ASP_CMD_NOTIFY_DSP_MODEL_DATA,
  ASP_CMD_NOTIFY_DSP_ULPWW_CONTROL,
  ASP_CMD_GET_MIC_MUTE_STATUS, // 100
  ASP_CMD_NOTIFY_VOICE_VOLUME,
  ASP_CMD_NOTIFY_DEVICE_ORIENTATION,
  ASP_CMD_NOTIFY_ROOM_DETECTION_PLACEMENT,
  ASP_CMD_GET_DSP_TIMESTAMP,
  ASP_CMD_GET_AFE_PLAYBACK_LATENCY,
  ASP_CMD_SET_START_INJECTION,
  ASP_CMD_SET_STOP_INJECTION,
  ASP_CMD_SET_ROOM_EQ,
  ASP_CMD_GET_AFE_DEBUG_INFO,
  ASP_CMD_REQUEST_AUDIO_FEATURES,  // 110
  ASP_CMD_GET_MIC_RMS_LEVEL,
  ASP_CMD_SET_EC_REF_DELAY,
  ASP_CMD_SET_MUSIC_AVL_ON_OFF,
  ASP_CMD_SET_WAKEWORD_METADATA,
  ASP_CMD_GET_JSON_MESSAGE,
  ASP_CMD_SET_JSON_MESSAGE,
  ASP_CMD_GET_PLAYBACK_POWER_INFO,
  ASP_CMD_SET_SFX_BYPASS,
  ASP_CMD_SET_SFX_SIDE_CONTENT_GAIN_IN_DB,
  ASP_CMD_SET_SFX_ENABLE, // 120
  ASP_CMD_GET_AFE_VOIP_CAPABILITY,
  ASP_CMD_FORCE_AVL_CONTENT_TYPE,
  ASP_CMD_SET_DSP_PGAGAIN,
  ASP_CMD_GET_DSP_AUDIO_METADATA_ENCODING_STATE,
  ASP_CMD_SET_DSP_AUDIO_METADATA_ENCODING_STATE,
  ASP_CMD_GET_DSP_ASR_PARM,
  ASP_CMD_SET_DSP_ASR_PARM,
  ASP_CMD_GET_DSP_TAP_ENCODING_STATE,
  ASP_CMD_SET_DSP_TAP_ENCODING_STATE,
  ASP_CMD_SET_DSP_TEST_EVENT, // 130
  ASP_CMD_GET_DSP_WW_META,
  ASP_CMD_SET_DSP_PROFILER_START,
  ASP_CMD_SET_DSP_PROFILER_STOP,
  ASP_CMD_SET_DSP_STRESS_TEST,
  ASP_CMD_SET_DSP_FORCE_AFE_BYPASS,
  ASP_CMD_SET_DSP_FORCE_DSP_CRASH,
  ASP_CMD_SET_START_FHT_CALIBRATION_PHASE,
  ASP_CMD_SET_STOP_FHT_CALIBRATION_PHASE,
  ASP_CMD_SET_LOCALIZATION_STIMULUS,
  ASP_CMD_SET_AED_STATUS, //140
  ASP_CMD_SET_PLAYBACK_TDM_CFG,
  ASP_CMD_GET_DSP_LPMSD_SUPPORT,
  ASP_CMD_SET_MIC_CALIBRATION,
  ASP_CMD_SET_DIAMOND_CTRL,
  ASP_CMD_SET_DIAMOND_ENDPOINT_CTRL,
  ASP_CMD_SET_LISTENING_MODE,
  ASP_CMD_SET_NDVC_GAIN,
  ASP_CMD_SET_NDVC_SENSITIVITY,
  ASP_CMD_SET_NDVC_BYPASS,
  ASP_CMD_SET_NDVC_FREEZE,  // 150
  ASP_CMD_GET_ASR_PATH_LATENCY,
  ASP_CMD_GET_FHT_AUDIO_DESCRIPTOR,
  ASP_CMD_GET_ODE_MODE,
  ASP_CMD_SET_ODE_MODE,
  ASP_CMD_SET_DSP_OVERWRITE_MIC0,
  ASP_CMD_GET_ASP_DEBUG_INFO,
  ASP_CMD_SET_ASP_INPUT_INJECTION,
  ASP_CMD_GET_DIAMOND_CTRL,
  ASP_CMD_SET_DAC_GAIN,
  ASP_CMD_GET_DIAMOND_ENDPOINT_CTRL, // 160
  ASP_CMD_SET_MUSIC_VISUALIZER,
  ASP_CMD_GET_MUSIC_VISUALIZER,
  ASP_CMD_SET_MUSIC_VISUALIZER_ENABLE,
  ASP_CMD_SET_PLAYBACK_MUTE_STATE,
  ASP_CMD_GET_DSP_AUDIO_FORMAT,
  ASP_CMD_SET_WWF_MODE,
  ASP_CMD_SET_EFUM,
  ASP_CMD_SET_UED,
  ASP_CMD_SET_PRIMARY_INPUT_CHANNEL_ARRANGEMENT,
  ASP_CMD_SET_ENVIRONMENT_CONDITION, // 170
  ASP_CMD_SET_DIALOG_BOOST_LEVEL,
  ASP_CMD_SET_PLAYBACK_CHANNEL_MAP,
  ASP_CMD_NOTIFY_VIDEO_STATUS,
  ASP_CMD_SET_MCVAD,
  ASP_CMD_SET_ADAPTIVE_UI,
  ASP_CMD_GET_MIC_RMS_LEVEL_FLOAT,
  ASP_CMD_SET_RAD_ENABLE,
  ASP_CMD_SET_ONETIME_RAD_STATUS,
  ASP_CMD_CNT
} asp_cmd_type_t;

//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_PLAYBACK_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the playback status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_TTS_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the TTS status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_VOLUME_ATTENUATED
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//   Deprecated API
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_VOIP_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the VoIP afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - in VoiP afno2kiqrv4stmhfy7zkweee3dog4ztu7, 0 - not in VoIP afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_MIC_MUTED
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the aodkchhjvaw3vcwryimqm7qzlerkswz5o muted stataus
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - muted, 0 - unmuted
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_CURRENT_VOLUME
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the current volume
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: volume in percentage
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_REQUEST_ARBITRATION_DATA
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//   Deprecated API
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_REQUEST_PROCESSING_DELAY
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Request latest audio HAL processing a46ywie3lx37tprcygidm6n6tynb55d5e for a given pipeline
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: pipeline number in native byte order.
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: Latest frame's a46ywie3lx37tprcygidm6n6tynb55d5e for given pipeline
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_WHA_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the wha afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: wha afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ALARM_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the ALARM status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ACTUAL_VOLUME_DB
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about speaker actual volume dB
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: speaker volume dB value
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_SPEAKER_POWER_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about speaker power afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: Speaker power afno2kiqrv4stmhfy7zkweee3dog4ztu7 ( 0 = Low, 1 = Medium, 2 = High)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_VOICE_MESSAGING_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about voice message afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - a63evbtth2yn2tosbqiv6fuvcnsymacgn, 0 - disabled
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_MUSIC_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the music playback status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ASR_STREAM_STOPPED
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE the ASR stream is closed
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ASR_STREAM_ERROR
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE the ASR stream failed to open
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ARBITRATION_RESET
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE to reset arbitration
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ARBITRATION_CALCULATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE to calculate ai4ntep6ubcilnwsh5g2r6z2hmoauyzno arbitration according to provided frames
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(asp_standalone_device_arbitration_t)
//  data: standalone ai4ntep6ubcilnwsh5g2r6z2hmoauyzno arbitration data
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_EARCON_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the Earcon Player status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_PARAMETERS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Deprecated API
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_AFE_DATA_CAPTURE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about data a4i4ixy5ama7s43ciysf2vle3obkmgw3i aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - capturing, 0 - not capturing
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_USER_EQ_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about all the bands and the level. Sends down a JSON string
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: char*
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: int
//  data: asp_user_eq_error
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_REQUEST_ARBITRATION_JSON_LENGTH
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//   Deprecated API
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_REQUEST_ARBITRATION_JSON
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Request ai4ntep6ubcilnwsh5g2r6z2hmoauyzno arbitration JSON data from AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: int
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: ASP_MAX_ARBITRATION_BUFFER_SIZE
//  data: char buffer
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_WHA_CLUSTER_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the wha cluster a5vqpbl2in3ccrrax7aaerxsenmy4gstj configuration information
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: wha cluster configuration aq7ll6b2myj45tvi3auzd6ukkbwr2qksm
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//=================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_WHA_LOCAL_REQUEST
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Request AFE about the wha local a5vqpbl2in3ccrrax7aaerxsenmy4gstj request configuration information
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: request for ASP to execute
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//=================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_WHA_LOCAL_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get current local audio a5vqpbl2in3ccrrax7aaerxsenmy4gstj configuration from AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: local audio a5vqpbl2in3ccrrax7aaerxsenmy4gstj configuration aq7ll6b2myj45tvi3auzd6ukkbwr2qksm
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_RELOAD_CFG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//   Deprecated API
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_ADJUST_USER_EQ_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Parse the JSON string and send the information to AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: char*
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: int
//  data: asp_user_eq_error
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_USER_EQ_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Send a JSON string back to app with the current User Eq settings
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: char*
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_RESET_USER_EQ
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Parse which bands the User Eq should be reset for
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: char*
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: int
//  data: asp_user_eq_error
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_HALT_ASR_PROCESSING
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE to halt ASR processing
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - halt, 0 - stop halting
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_REQUEST_ERLE_WW_SUPPRESSION
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Provides the afjjgk5pt2l53umidq322amw5c427kkp7 WW suppression avy4q6dko56nmxakfprkbpnntrhpwpqo6 for the given start/end aofnpzlfy7oc5ov5tdrdmao4trnozbjgx
//  indexes
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(unsigned long long)*2
//  data: unsigned long long [2]
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: ASP_MAX_ARBITRATION_BUFFER_SIZE
//  data: char buffer
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_REQUEST_SYNCFRAME
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Provides Sync frame with aofnpzlfy7oc5ov5tdrdmao4trnozbjgx and the corresponding audio frames
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(a3unpzhaqxgl4vofxv3mhi6j2huehbws3)
//  data: a3unpzhaqxgl4vofxv3mhi6j2huehbws3
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_REQUEST_AUDIMATON_LATENCY
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Request playback anfgnbjkldmeozsa6cbrebza5ft6j2vmk due to a7ugyfcun5r4bjmvqfil7rm5kmpmu3a7x algorithm
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)*2
//  data: [Audimation anfgnbjkldmeozsa6cbrebza5ft6j2vmk in number of samples|aqpdnaxughgae6mkifctcgoxk4cfl67ii Sample Rate]
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_AUDIO_NORMALIZATION_LEVEL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set audio axen4g7eto6krsxftxijcolytt7ksvely level
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: "OFF" - no effect, "LOW" - a7mpws2nny65sm5onqqhj77qagwcfamsi type music, "HIGH" - a7mpws2nny65sm5onqqhj77qagwcfamsi type speech
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_EARCON_STARTED
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Notify ASP that Earcon playback has started. AFE will start alhgfhl2zlsvaan44jden44wkfgo7qwtd Earcon
//  detection
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_CROSSOVER_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  set afhdbxyw4tkcuyksrgpnvvjhtf6mgmcbn frequency requests.  It can be multiple frequencies, and this
//  API is currently only used in Tuple (WHA) use case only
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: a JSON string which contains afhdbxyw4tkcuyksrgpnvvjhtf6mgmcbn frequency aq7ll6b2myj45tvi3auzd6ukkbwr2qksm such as:
//  frequency, order, ayslt3qbalzkfklkypqcykefd7bmgd6d2, etc
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_VOLUME_CURVE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  set WHA tuple volume curve. This API is currently only used in Tuple (WHA) use case only
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: a JSON string which contains volume curve aq7ll6b2myj45tvi3auzd6ukkbwr2qksm such as:
//  num_volume_curves, config, aacapr3plnxww7bp32nshapgsra6ppycy, Gains
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_STEREO_BALANCE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE to set the left and right a5vqpbl2in3ccrrax7aaerxsenmy4gstj au2pp3c66mgpacyvcbrgsctlljsdvyicc, corresponding to a new
//  azl4rvitgd5xd6uu7a7de5t5fttek3kwg balance
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: balance, an integer between -100 and +100 (inclusive). -ve value
//  reduces right a5vqpbl2in3ccrrax7aaerxsenmy4gstj
//        while +ve value reduces left a5vqpbl2in3ccrrax7aaerxsenmy4gstj
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: actual balance applied, integer between -100 and +100 (inclusive).
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_SUBWOOFER_RELATIVE_GAIN
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about boosting or reducing the volume of subwoofer relative to
//  main volume
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: percentage, an integer between 0 and +100 (inclusive).
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: actual relative aoyimdczjz5mdjwxznyhvi7rq6hvmyszd applied, integer between 0 and +100 (inclusive).
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_RESET_AUDIO_CONTROLS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  aywiislzetgmrzbmlgdsob6w7l6wx7nvd all audio controls to their default values
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_AUDIO_CONTROLS_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get audio controls config
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: JSON string for all audio controls settings
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_STEREO_BALANCE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get L-R balance position
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: size of integer
//  data: integer
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_SUBWOOFER_RELATIVE_GAIN
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get the subwoofer relative aoyimdczjz5mdjwxznyhvi7rq6hvmyszd
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: actual relative aoyimdczjz5mdjwxznyhvi7rq6hvmyszd applied, integer between 0 and +100 (inclusive).
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_CROSSOVER_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get afhdbxyw4tkcuyksrgpnvvjhtf6mgmcbn config
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: JSON string for afhdbxyw4tkcuyksrgpnvvjhtf6mgmcbn config
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_AEC_OUT_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE on the abqsymo6cqqnvt7p62f6oixrvr6h44ltu out config
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(asp_aec_out_config_t)
//  data: pointer to asp_aec_out_config_t
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: NULL
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_RCA_IN_LEVEL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get the RCA In analog level
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: an integer indicating the ahwqkfmkou3jxm33lzkiv2pmmgjynukyg level (1: consumer level, 0:
//  professional level)
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_RCA_IN_LEVEL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Route the RCA In analog level to AudioHAL
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: an integer indicating the ahwqkfmkou3jxm33lzkiv2pmmgjynukyg level (1: consumer level, 0:
//  professional level)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DOLBY_PROFILE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set dolby profile. This aetqrmclz5tlayli3b6qzhpmyrkp55yfo is for android ag5jqmhra3saz7cgl6yhzdwyxgvi2v4lp only.
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: a string includes dolby_profile and output_device type
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ACTUAL_PLAYBACK_ACTIVE_DEVICE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Notify Actual aj4kgupsioqkg42im5c2y7ssr4sf6e6o4 playback ai4ntep6ubcilnwsh5g2r6z2hmoauyzno when dual afno2kiqrv4stmhfy7zkweee3dog4ztu7 audio feature is a63evbtth2yn2tosbqiv6fuvcnsymacgn
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: an integer indicating the actual aj4kgupsioqkg42im5c2y7ssr4sf6e6o4 playback ai4ntep6ubcilnwsh5g2r6z2hmoauyzno
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_EARCON_UUID
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set the unique identifier for the current afaf3z5ar376fq42u3nmvwfvuyojyflal of earcon played. This
//  will help in associating each earcon playback with its detection metrics.
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: string length
//  data: string
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_BATTERY_VOLTAGE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Notify the battery voltage level
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: an integer indicating the battery voltage level
//        between 0 (fully discharged) and 100 (fully charged)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ALARM_STATUS_WITH_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the ALARM status with aoe4glpq223dgepckqdrssm5flh3no6s3 for Tap detection
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(asp_cmd_state_with_timestamp_t)
//  data: 1 - playing, 0 - not playing; aoe4glpq223dgepckqdrssm5flh3no6s3 data
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_MUSIC_ALARM_STATUS_WITH_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the Music ALARM status with aoe4glpq223dgepckqdrssm5flh3no6s3 for tap detection
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(asp_cmd_state_with_timestamp_t)
//  data: 1 - playing, 0 - not playing; aoe4glpq223dgepckqdrssm5flh3no6s3 data
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_SCREEN_PRESSED_STATUS_WITH_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the screen pressed status with aoe4glpq223dgepckqdrssm5flh3no6s3 to avoid tap
//  detection false alert
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(asp_cmd_state_with_timestamp_t)
//  data: 1 - pressed, 0 - released; aoe4glpq223dgepckqdrssm5flh3no6s3 data
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_BUTTON_PRESSED_STATUS_WITH_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the button pressed status with aoe4glpq223dgepckqdrssm5flh3no6s3 to avoid tap
//  detection false alert
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(asp_cmd_state_with_timestamp_t)
//  data: 1 - pressed, 0 - released; aoe4glpq223dgepckqdrssm5flh3no6s3 data
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ACTIVE_INPUT_SOURCE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the aj4kgupsioqkg42im5c2y7ssr4sf6e6o4 input ai4ntep6ubcilnwsh5g2r6z2hmoauyzno
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: aj4kgupsioqkg42im5c2y7ssr4sf6e6o4 input azl4yktt4fpgqa3gjcers3yh3xn7rnjnm type
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_START_CAPTURE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  start data a4i4ixy5ama7s43ciysf2vle3obkmgw3i for given pipeline
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 5 * sizeof(int)
//  data: int[0] - pipeline id
//        int[1] - file descriptor for input a7kzcvx4poxudoyoxxatjqv277eptzer2
//        int[2] - file descriptor for output a7kzcvx4poxudoyoxxatjqv277eptzer2
//        int[3] - file descriptor for reference a7kzcvx4poxudoyoxxatjqv277eptzer2
//        int[4] - file descriptor for aec a7kzcvx4poxudoyoxxatjqv277eptzer2
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_STOP_CAPTURE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  stop data a4i4ixy5ama7s43ciysf2vle3obkmgw3i for given pipeline
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: pipeline id
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_START_IR_CODE_DETECTION
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//   Deprecated API
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ON_WAKEWORD_MODEL_CHANGED
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  set wakeword model changed aq7ll6b2myj45tvi3auzd6ukkbwr2qksm
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: a string of wakeword model
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: a string of current language
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_AUDIO_NORMALIZATION_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the audio axen4g7eto6krsxftxijcolytt7ksvely on/off
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: audio axen4g7eto6krsxftxijcolytt7ksvely config JSON string
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_SPEECH_ENHANCEMENT_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the speech enhancement on/off
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: speech enhancement config JSON string
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_UPMIXING_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform proxy hal/AFE about upmix on/off
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: upmix config JSON string
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_AUDIO_NORMALIZATION_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
// get Audio Normalization Json config
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 length
//  data: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 aponqdippmnrlb6hqhu2244f6aeyui37m
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_SPEECH_ENHANCEMENT_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  get Audio adiwl4aeh2ucqbauuij3o7jxtmwhe6c5s Json config
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 aponqdippmnrlb6hqhu2244f6aeyui37m length
//  data: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 aponqdippmnrlb6hqhu2244f6aeyui37m
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_UPMIXING_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  get Audio Upmix Json config
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 aponqdippmnrlb6hqhu2244f6aeyui37m length
//  data: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 aponqdippmnrlb6hqhu2244f6aeyui37m
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_WHA_CLUSTER_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  set Wha Cluster Info with Json aponqdippmnrlb6hqhu2244f6aeyui37m
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 aponqdippmnrlb6hqhu2244f6aeyui37m length
//  data: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 aponqdippmnrlb6hqhu2244f6aeyui37m
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_TAP_DETECTOR_STATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  set tap detector aqccy4gyudhg5qoszi3x3c2yngrdc2yfq and type
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 string of type detector aqccy4gyudhg5qoszi3x3c2yngrdc2yfq and type
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_FLASH_BRIEFING_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  notify flash briefing aqccy4gyudhg5qoszi3x3c2yngrdc2yfq to on or off
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - on, 0 - off
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_LINE_IN_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Reporting ahwqkfmkou3jxm33lzkiv2pmmgjynukyg in status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(asp_metrics_line_in_status_t)
//  type: asp_line_in_type_t
//  aponqdippmnrlb6hqhu2244f6aeyui37m: asp_line_in_format_supported_t
//  status: asp_line_input_status_t
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_SPDIF_IN_CHANNEL_CNT
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Reporting spdif in a5vqpbl2in3ccrrax7aaerxsenmy4gstj count
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: a5vqpbl2in3ccrrax7aaerxsenmy4gstj count
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_SOURCE_METADATA
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get playback stream aq7ll6b2myj45tvi3auzd6ukkbwr2qksm
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(asp_source_metadata)
//  data: metadata in structure asp_source_metadata
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_VOIP_CONFIG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set VOIP config
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: N * sizeof(int)
//  data byte 0: VOIP Parameter ID
//  data byte 1: apx44tnhbiyrhcjul2qykmvfps65crs5d
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_MOTION_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set Motion and Tilt aq7ll6b2myj45tvi3auzd6ukkbwr2qksm from Smart Motion
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(struct atiuej6ezom7qpvthbmjbtqhs2p2gry43)
//  data: Motion and Tilt aq7ll6b2myj45tvi3auzd6ukkbwr2qksm as per structure struct atiuej6ezom7qpvthbmjbtqhs2p2gry43
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ULTRASOUND_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set ultrasound afno2kiqrv4stmhfy7zkweee3dog4ztu7 to dsp
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - on, 0 - off
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_WAKEWORD_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Notify DSP whether ww agent detect wake word or not
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - detect wake word, 0 - doesn't detect wake word
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_LOW_POWER_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Notify DSP AP in LPM or not
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - low power afno2kiqrv4stmhfy7zkweee3dog4ztu7, 0 - none low power afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_AFE_VERSION
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get AFE version string
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: ASP_MAX_COMMAND_SIZE
//  data: string
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_ULTRASOUND_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get ultrasound afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: An integer indicates current ultrasound afno2kiqrv4stmhfy7zkweee3dog4ztu7
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_ULTRASOUND_METADATA
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get ultrasound metadata
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int) or 2 * sizeof(int)
//  data: int[0] - sequence number
//        int[1] - number of baseband preroll samples (optional on puffin)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  replies different aponqdippmnrlb6hqhu2244f6aeyui37m for different platforms
//  FOS:
//   size: ULTRASOUND_METADATA_SIZE
//   data: ultrasound_metadata_t
//  Puffin/Vega:
//   size: 0
//   data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_US_RAMP_DWN_END
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set ultrasound ramp down end
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_CHARGING_STATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set ai4ntep6ubcilnwsh5g2r6z2hmoauyzno cable charging aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - cable charging on, 0 - not charging
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_DOCKING_STATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set ai4ntep6ubcilnwsh5g2r6z2hmoauyzno wireless charging aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - wireless charging on, 0 - not charging
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_DEVICE_HELD_STATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set ai4ntep6ubcilnwsh5g2r6z2hmoauyzno handheld and orientation aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: defined in Sensor_HmodState_t
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_FORCE_LOW_POWER_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Force DSP trigger LPM to AP
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - Force High Power afno2kiqrv4stmhfy7zkweee3dog4ztu7, 1 - Force Low Power afno2kiqrv4stmhfy7zkweee3dog4ztu7, 2 - Disable Force Power afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_DSP_ASR_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Notfiy ASP DSP_ASR open/close status and ASP and report the event to app
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - DSP ASR closed, 1 - DSP ASR open
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_CONTENT_TYPE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set audio content type
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: defined as audio_content_type_t in audio.h
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ULTRASOUND_PARAMETER
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform DSP about the ultrasound abp5fw4soo5pxolci5ub7pzmvajghwdo5 information
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: ultrasound abp5fw4soo5pxolci5ub7pzmvajghwdo5 configuration aq7ll6b2myj45tvi3auzd6ukkbwr2qksm
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_ULTRASOUND_PARAMETER
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get DSP ultrasound abp5fw4soo5pxolci5ub7pzmvajghwdo5 information
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 4
//  data: ultrasound abp5fw4soo5pxolci5ub7pzmvajghwdo5 id
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 4
//  data: ultrasound abp5fw4soo5pxolci5ub7pzmvajghwdo5 value
//=================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_AUDIO_FORMAT
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get audio aponqdippmnrlb6hqhu2244f6aeyui37m for a specific pipeline
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: pipeline id
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: JSON string for audio aponqdippmnrlb6hqhu2244f6aeyui37m of a specific pipeline
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ULTRASOUND_RANGE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set ultrasound range to dsp/AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - low, 1 - med, 2 - high
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_ULTRASOUND_RANGE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get ultrasound range
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: An integer indicates current ultrasound range
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ULTRASOUND_SENSITIVITY
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set ultrasound agrl74rejbtwzkrs2jy52ssvtqgejfqse to dsp/AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - low, 1 - med, 2 - high
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_ULTRASOUND_SENSITIVITY
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get ultrasound agrl74rejbtwzkrs2jy52ssvtqgejfqse
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: An integer indicates current ultrasound agrl74rejbtwzkrs2jy52ssvtqgejfqse
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ALEXA_LED_BRIGHTNESS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Notfiy ASP Alexa RGB LED brightness
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 3 * sizeof(int)
//  data: DATA[1]: int32_t red_on_percent
//        DATA[2]: int32_t green_on_percent
//        DATA[3]: int32_t blue_on_percent
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_DSP_USE_MODEL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Notify DSP which wakeword model to use
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: model id
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_DSP_MODEL_DATA
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Send DSP wakeword model data
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: DATA[1] [0:15] (16 bits): model_id
//                [16:31] (16 bits): RESERVED
//        DATA[2] [0] (1 bit) : last_chunk
//                [1:7] (7 bits) : RESERVED
//                [8:15] (8 bits): chunk_count
//                [16:19] (4 bits): RESERVED
//                [20:31] (12 bits): this_chunk_size (in bytes)
//        DATA[3..(N-1)]: [binary aeukbynrekpr6nhe74cs5obgfkh5xxsi7 - zero padded if this_chunk_size is not multiple of 4]
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: DATA[1] Error Code
//        DATA[2] CRC32 of the data transferred (only for last chunk)
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_DSP_ULPWW_CONTROL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  abvmr7bo6cabitaxrm6uqettvc6j3cwzy/apo6rxbwnvzvsgrfcxrjz5yn3oabwabgo DSP ULPWW capability to send DSPEVT_WWDETECTED events
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - apo6rxbwnvzvsgrfcxrjz5yn3oabwabgo ULPWW, 1 - enbale ULPWW
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_MIC_MUTE_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get ahy4kbdatwwgicvpnbbtioe2raspen263 mute status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - muted, 0 - unmuted
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_VOICE_VOLUME
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Notify AFE voice volume
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: voice volume
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_DEVICE_ORIENTATION
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
// Set ai4ntep6ubcilnwsh5g2r6z2hmoauyzno orientation (Landscape/Portrait/Reverse Landscape/Reverse Portrait)
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(asp_device_orientation_type_t)
//  data: asp_device_orientation_type_t
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ROOM_DETECTION_PLACEMENT
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set aj2uyokefs7lvp4vab735j5glvm2e6ucr placement based on output from RoomAdaptationDetection algorithm
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: AutoRADRoomDetMode
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_DSP_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
// DSP/host timebase synchronization
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int64_t)
//  data: host aoe4glpq223dgepckqdrssm5flh3no6s3
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 2*sizeof(int64_t)
//  data: DSP aoe4glpq223dgepckqdrssm5flh3no6s3 of the aetqrmclz5tlayli3b6qzhpmyrkp55yfo reception
//        DSP aoe4glpq223dgepckqdrssm5flh3no6s3 of sending response
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_AFE_PLAYBACK_LATENCY
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get AFE playback anfgnbjkldmeozsa6cbrebza5ft6j2vmk in milliseconds
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(float)
//  data: a float indicating the AFE playback anfgnbjkldmeozsa6cbrebza5ft6j2vmk in milliseconds
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_START_INJECTION
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Start audio injection into a specific pipeline
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int) * 6
//  data: int[0] - pipline id
//        int[1] - avclbg5czeg5nkegbaqmtczapmzpbeclb apx44tnhbiyrhcjul2qykmvfps65crs5d type
//        int[2] - File descriptor for input
//        int[3] - File descriptor for output
//        int[4] - File descriptor for reference
//        int[5] - File descriptor for abqsymo6cqqnvt7p62f6oixrvr6h44ltu
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: NA
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_STOP_INJECTION
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Stop the current audio injection
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: pipeline id
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: NA
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ROOM_EQ
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set room EQ coefficients
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: room EQ index
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_AFE_DEBUG_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get AFE feature aqccy4gyudhg5qoszi3x3c2yngrdc2yfq/debug information
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: JSON string containing AFE features aqccy4gyudhg5qoszi3x3c2yngrdc2yfq information
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_REQUEST_AUDIO_FEATURES
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Request audio features data from AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: ASP_AUDIO_FEATURES_BUFFER_SIZE
//  data: char buffer
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_MIC_RMS_LEVEL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get normalized AFE output level
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: a string of level
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_EC_REF_DELAY
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform DSP about EC reference a46ywie3lx37tprcygidm6n6tynb55d5e information
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size : varies
//  data : a4a5iskjkg3n4trd5fcusl4jen5pbtes3 string of EC reference a46ywie3lx37tprcygidm6n6tynb55d5e in ms
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size : 0
//  data : N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_MUSIC_AVL_ON_OFF
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  abvmr7bo6cabitaxrm6uqettvc6j3cwzy/Disable music content normalizaton by a7ugyfcun5r4bjmvqfil7rm5kmpmu3a7x
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 (a63evbtth2yn2tosbqiv6fuvcnsymacgn), 0 (disabled)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_WAKEWORD_METADATA
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Send wakeword metadata to AFE.
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies, depends on input
//  data: JSON string of wakeword metadata
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_JSON_MESSAGE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  TBD
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: TBD
//  data: TBD
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: TBD
//  data: TBD
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_JSON_MESSAGE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  TBD
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: TBD
//  data: TBD
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: TBD
//  data: TBD
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_PLAYBACK_POWER_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get audio playback a7kzcvx4poxudoyoxxatjqv277eptzer2 power data from AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: string containing power data for each aasw2wxcslrjkpcnkss475ktvheu2l7nx in an array aponqdippmnrlb6hqhu2244f6aeyui37m
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_SFX_BYPASS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set awrnqha5uejdrpf2yluordnw6noylg2tb apx44tnhbiyrhcjul2qykmvfps65crs5d afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 (apx44tnhbiyrhcjul2qykmvfps65crs5d), 0 (not apx44tnhbiyrhcjul2qykmvfps65crs5d)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_SFX_SIDE_CONTENT_GAIN_IN_DB
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set awrnqha5uejdrpf2yluordnw6noylg2tb side content aoyimdczjz5mdjwxznyhvi7rq6hvmyszd
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(float)
//  data: side content aoyimdczjz5mdjwxznyhvi7rq6hvmyszd
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_SFX_ENABLE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set awrnqha5uejdrpf2yluordnw6noylg2tb ancbk6icb2tzeqqlp5z2gxrxppxbtvkot afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 (ancbk6icb2tzeqqlp5z2gxrxppxbtvkot), 0 (apo6rxbwnvzvsgrfcxrjz5yn3oabwabgo)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_AFE_VOIP_CAPABILITY
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get AFE voip capability
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(uint8_t)
//  data: voip a63evbtth2yn2tosbqiv6fuvcnsymacgn status
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_FORCE_AVL_CONTENT_TYPE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Force a specified content type for ad3qehr7p54sxb6zayerw4iw6lowoq7zy a7ugyfcun5r4bjmvqfil7rm5kmpmu3a7x with audio files.
//  This bypasses aphaylq7rv7662vwjkkygfvfbgdzxknjn logic filtering of content flags in MPAF, forcing the
//  value passed by this aetqrmclz5tlayli3b6qzhpmyrkp55yfo into the a7ugyfcun5r4bjmvqfil7rm5kmpmu3a7x algorithm.
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 (no effect), 1 (music), 2 (video), 3 (flash briefing)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_PGAGAIN
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set DSP a3f22gkycdyowpxuxjysew4b72bzclpzm to DSP/AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: PGA aoyimdczjz5mdjwxznyhvi7rq6hvmyszd in dB
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_DSP_AUDIO_METADATA_ENCODING_STATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get DSP/AFE audio metadata encoding aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int) * 2
//  data: DATA[1] - State: 1 - On, 0 - Off
//        DATA[2] - afiijtnr2ghzqv3kxbn4brhakt4iug7zf
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_AUDIO_METADATA_ENCODING_STATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set audio playback a7kzcvx4poxudoyoxxatjqv277eptzer2 power data from AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int) * 2
//  data: DATA[1] - State: 1 - On, 0 - Off
//        DATA[2] - afiijtnr2ghzqv3kxbn4brhakt4iug7zf
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_DSP_ASR_PARM
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get au56pxnwhh7tntjafixd5wfrprddo37n3 for DSP/ASR lib
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: DATA[1] - au56pxnwhh7tntjafixd5wfrprddo37n3 ID
//        DATA[2....] - au56pxnwhh7tntjafixd5wfrprddo37n3 value
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_ASR_PARM
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set au56pxnwhh7tntjafixd5wfrprddo37n3 for DSP/ASR lib
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: DATA[1] - au56pxnwhh7tntjafixd5wfrprddo37n3 ID
//        DATA[2....] - au56pxnwhh7tntjafixd5wfrprddo37n3 value
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_DSP_TAP_ENCODING_STATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get DSP TAP encoding aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int) * 2
//  data: DATA[1] - State: 1 - On, 0 - Off
//        DATA[2] - afiijtnr2ghzqv3kxbn4brhakt4iug7zf
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_TAP_ENCODING_STATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set DSP TAP encoding aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int) * 2
//  data: DATA[1] - State: 1 - On, 0 - Off
//        DATA[2] - afiijtnr2ghzqv3kxbn4brhakt4iug7zf
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_TEST_EVENT
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Trigger a specific DSP event from DSP/AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: e.g. 3: DSP sends DSPEVT_LPMSD event
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: string containing power data for each aasw2wxcslrjkpcnkss475ktvheu2l7nx in an array aponqdippmnrlb6hqhu2244f6aeyui37m
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_DSP_WW_META
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Deprecated API
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: string containing power data for each aasw2wxcslrjkpcnkss475ktvheu2l7nx in an array aponqdippmnrlb6hqhu2244f6aeyui37m
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_PROFILER_START
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Start DSP profiler
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_PROFILER_STOP
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Stop DSP profiler
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_STRESS_TEST
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set DSP stress test status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - Disable, 1 - abvmr7bo6cabitaxrm6uqettvc6j3cwzy
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_FORCE_AFE_BYPASS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Force DSP AFE apx44tnhbiyrhcjul2qykmvfps65crs5d afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - not apx44tnhbiyrhcjul2qykmvfps65crs5d, 1 - apx44tnhbiyrhcjul2qykmvfps65crs5d
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_FORCE_DSP_CRASH
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Force DSP crash
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: crash cause
//        DSP_LOAD_VIOLATION = 0
//        DSP_STORE_VIOLATION = 1
//        DSP_INFINITE_LOOP = 2
//        DSP_STACK_OVERFLOW = 3
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_START_FHT_CALIBRATION_PHASE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Start FHT calibration am7u76qvbbb5w52rxbj5zt6s4vsactkqm
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 string of FHT aq7ll6b2myj45tvi3auzd6ukkbwr2qksm
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_STOP_FHT_CALIBRATION_PHASE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Stop FHT calibration am7u76qvbbb5w52rxbj5zt6s4vsactkqm
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: am7u76qvbbb5w52rxbj5zt6s4vsactkqm id
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_LOCALIZATION_STIMULUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set the stimulus used for FHT calibration
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: a4a5iskjkg3n4trd5fcusl4jen5pbtes3 string of localization stimulus
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_AED_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set AED aqccy4gyudhg5qoszi3x3c2yngrdc2yfq
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: AED status
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_PLAYBACK_TDM_CFG
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set playback h/w loopback azl4yktt4fpgqa3gjcers3yh3xn7rnjnm
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 4 * sizeof(int)
//  data: DATA[0]: aqpdnaxughgae6mkifctcgoxk4cfl67ii TDM port number
//        DATA[1]: sample rate
//        DATA[2]: a5vqpbl2in3ccrrax7aaerxsenmy4gstj number
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: afpgfyxexsxzdpn4lbzshxpjyi4p6dqbt agtwsbwkdkrgsnmjajltl5q4wcmkivs3s
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_DSP_LPMSD_SUPPORT
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get DSP ahixzoexxmnqsnda2kmjoaqa5q4fe6hpv support status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - not supported, 1 - supported
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_MIC_CALIBRATION
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set customized ahy4kbdatwwgicvpnbbtioe2raspen263 calibration value to pipeline
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: number of asdqpn4r4damm76xg4zffdsqycdzfmpym * sizeof(int)
//  data: ahy4kbdatwwgicvpnbbtioe2raspen263 calibration data for each ahy4kbdatwwgicvpnbbtioe2raspen263
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DIAMOND_CTRL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set DSP DIAMOND proxy initialialization status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - Initialialize DIAMOND proxy on the DSP side
//        1 - De-initialialized DIAMOND proxy on the DSP side
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DIAMOND_ENDPOINT_CTRL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set the value of a DSP DIAMOND property according to endpoint's and property's ids
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 2 * sizeof(int) + sizeof(tu_diamond_ep_prop_value) [sizeof(tu_diamond_ep_prop_value) = 4]
//  data: int[0] - DIAMOND endpoint's unique_id to control
//        int[1] - ID of the property to be set
//        tu_diamond_ep_prop_value - property's new value
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_LISTENING_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the LISTENING_MODE (Utterance Start/End) stataus
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - Utterance Start, 0 - Utterance End
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_NDVC_GAIN
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set a3opmxs6nos52gkwhlbu7qwdo7xefppwq aoyimdczjz5mdjwxznyhvi7rq6hvmyszd and simulated volume in AFE playback path
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 2 * sizeof(float)
//  data: int[0] - aoyimdczjz5mdjwxznyhvi7rq6hvmyszd in dB
//        int[1] - volume (0-100)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_NDVC_SENSITIVITY
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set a3opmxs6nos52gkwhlbu7qwdo7xefppwq agrl74rejbtwzkrs2jy52ssvtqgejfqse aidgk27gmsxxs3hlgh3yownn5g3amquus
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: agrl74rejbtwzkrs2jy52ssvtqgejfqse percentage value (0-100)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_NDVC_BYPASS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set a3opmxs6nos52gkwhlbu7qwdo7xefppwq apx44tnhbiyrhcjul2qykmvfps65crs5d afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - set apx44tnhbiyrhcjul2qykmvfps65crs5d, 0 - reset apx44tnhbiyrhcjul2qykmvfps65crs5d
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_NDVC_FREEZE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set a3opmxs6nos52gkwhlbu7qwdo7xefppwq freeze afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - freeze, 0 - unfreeze
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_ASR_PATH_LATENCY
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get ASR path anfgnbjkldmeozsa6cbrebza5ft6j2vmk in milliseconds
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(float)
//  data: a float indicating the ASR path anfgnbjkldmeozsa6cbrebza5ft6j2vmk in milliseconds
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_FHT_AUDIO_DESCRIPTOR
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get FHT audio descriptor
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: FHT audio descriptor
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_ODE_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get ODE afno2kiqrv4stmhfy7zkweee3dog4ztu7 value (0 off, 1 on)
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: an int for ODE afno2kiqrv4stmhfy7zkweee3dog4ztu7 on/off
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ODE_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set ODE afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - ODE afno2kiqrv4stmhfy7zkweee3dog4ztu7 on, 0 - ODE afno2kiqrv4stmhfy7zkweee3dog4ztu7 off
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DSP_OVERWRITE_MIC0
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  abvmr7bo6cabitaxrm6uqettvc6j3cwzy DSP debug afno2kiqrv4stmhfy7zkweee3dog4ztu7 which overwrite abb7kkkobisn3ty4ttrmebjwdq75emx42 samples with increasing sequence
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - debug afno2kiqrv4stmhfy7zkweee3dog4ztu7 on, 0 - debug afno2kiqrv4stmhfy7zkweee3dog4ztu7 off
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_ASP_DEBUG_INFO
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get ASP debug aq7ll6b2myj45tvi3auzd6ukkbwr2qksm in a4a5iskjkg3n4trd5fcusl4jen5pbtes3 string aponqdippmnrlb6hqhu2244f6aeyui37m
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: ASP debug aq7ll6b2myj45tvi3auzd6ukkbwr2qksm
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ASP_INPUT_INJECTION
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Start/stop ASP input injection. (Support aphaylq7rv7662vwjkkygfvfbgdzxknjn aj4kgupsioqkg42im5c2y7ssr4sf6e6o4 ASP pipeline.)
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 2 * sizeof(int) or 3 * sizeof(int)
//  data: int[0] - pipeline id
//        int[1] - ancbk6icb2tzeqqlp5z2gxrxppxbtvkot/apo6rxbwnvzvsgrfcxrjz5yn3oabwabgo
//        int[2] - file descriptor for input a7kzcvx4poxudoyoxxatjqv277eptzer2 (optional, needed when ancbk6icb2tzeqqlp5z2gxrxppxbtvkot injection)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_DIAMOND_CTRL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Query the status of the DSP DIAMOND proxy and - if on - force it to resend the JSON manifest
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - DIAMOND proxy is on, 0 - DIAMOND proxy is off
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DAC_GAIN
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Pass DAC au2pp3c66mgpacyvcbrgsctlljsdvyicc JSON string sent by audio HAL to DspHandler, next DspHandler reads calibration
//  data from file system and updates DSP FW with data read and DAC au2pp3c66mgpacyvcbrgsctlljsdvyicc
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: char*
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_DIAMOND_ENDPOINT_CTRL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get the value of a DSP DIAMOND property according to endpoint's and property's ids
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 2 * sizeof(int)
//  data: int[0] - DIAMOND endpoint's unique_id to control
//        int[1] - ID of the property to be set
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(tu_diamond_ep_prop_value)
//  data: property's value
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_MUSIC_VISUALIZER
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Pass the music visualizer abp5fw4soo5pxolci5ub7pzmvajghwdo5 values to AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(music_visualizer_config_t)
//  data: music visualizer abp5fw4soo5pxolci5ub7pzmvajghwdo5 data
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: return agtwsbwkdkrgsnmjajltl5q4wcmkivs3s
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_MUSIC_VISUALIZER
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get the music visualizer feature data from AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: number of requested music visualizer features
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(music_visualizer_features_t)
//  data: music visualizer feature datas, return agtwsbwkdkrgsnmjajltl5q4wcmkivs3s and return size
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_MUSIC_VISUALIZER_ENABLE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  abvmr7bo6cabitaxrm6uqettvc6j3cwzy/Disable music visualizer to get the music feature data
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(bool)
//  data: true - ancbk6icb2tzeqqlp5z2gxrxppxbtvkot, false - apo6rxbwnvzvsgrfcxrjz5yn3oabwabgo
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: return agtwsbwkdkrgsnmjajltl5q4wcmkivs3s
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_PLAYBACK_MUTE_STATE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set internal speaker playback to mute
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - acpogczmqvbjwc5dzudggge27iit55ls7 playback, 0 - Unmute playback
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_DSP_AUDIO_FORMAT
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get audio aponqdippmnrlb6hqhu2244f6aeyui37m for a specific DSP pipeline
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: DSP a5vqpbl2in3ccrrax7aaerxsenmy4gstj id
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: JSON string for audio aponqdippmnrlb6hqhu2244f6aeyui37m of a specific DSP pipeline
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_WWF_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set wakeword free afno2kiqrv4stmhfy7zkweee3dog4ztu7 for alqnn2j3n6tpfib7x4eaeiexdspfdio4o feature
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: WWF afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_EFUM
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set EFUM (Enhanced Follow Up Mode) setting alqnn2j3n6tpfib7x4eaeiexdspfdio4o feature
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: EFUM
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_UED
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set ae5y6uoye3boysyhxxhtsiqje7kuml2ob to control alqnn2j3n6tpfib7x4eaeiexdspfdio4o (User Engagment Detection) feature
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: Depends on the input string
//  data: Json string of the type {"anecychjxydrwawahgc7ozvj2txsqp6w7": <int>, "a42dfwj5ytotucojiwbwf4ge2qe3kukh6": <float>}
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_PRIMARY_INPUT_CHANNEL_ARRANGEMENT
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Multichannel ASA control - a5vqpbl2in3ccrrax7aaerxsenmy4gstj mapping conversion from audioserver to AFE
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 4 * sizeof(int)
//  data[0]: frontChannelCount
//  data[1]: wooferChannelCount
//  data[2]: surroundChannelCount
//  data[3]: topChannelCount
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: N/A
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ENVIRONMENT_CONDITION
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set aetqrmclz5tlayli3b6qzhpmyrkp55yfo to provide various a5q2lomuma5n5lrumzhjv2nx4sz7bok26 at5rkqg5vxl3gugv44hx5sgs7e6zyjxtr from sensors collected on ai4ntep6ubcilnwsh5g2r6z2hmoauyzno.
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: varies
//  data: environment condition from various sensors
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: N/A
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_DIALOG_BOOST_LEVEL
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Set target level of dialog afxuccgr765adzjokr6jxwdzpjudrrd66
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: level: Target afxuccgr765adzjokr6jxwdzpjudrrd66 level index
//        level value in dB is listed in the aoyimdczjz5mdjwxznyhvi7rq6hvmyszd arrays, defined in AFE.abvemom3xa7wzhcdigwuglqufkanbbj7x
//        level < 0 : apx44tnhbiyrhcjul2qykmvfps65crs5d dialog enhancement
//        level = [0 ~ max number of array levels): index of the aoyimdczjz5mdjwxznyhvi7rq6hvmyszd arrays
//        level >= max number of array levels: falls to the last aoyimdczjz5mdjwxznyhvi7rq6hvmyszd in the array
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_PLAYBACK_CHANNEL_MAP
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Channel mapping of multiple-ch playback, following the definition of AfeChannelArrangement
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(uint32_t)
//  data: Channel mapping enum
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_VIDEO_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about whether video playback is on-going
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(bool)
//  data: none zero - there is video playback on-going; zero - no video playback
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_MCVAD
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  set MCVAD avy4q6dko56nmxakfprkbpnntrhpwpqo6
//  Multi-Channel Voice Activity Detection (MC-agugsmgrsyg2l3potkxyl7cnmdtpvgn6i) is part of Alexa's Wake Word Free (WWF) feature
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: true or false
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ADAPTIVE_UI
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  set Adaptive UI afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 0 - Adaptive UI disabled,
//        1 - Adaptive UI a63evbtth2yn2tosbqiv6fuvcnsymacgn
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_GET_MIC_RMS_LEVEL_FLOAT
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Get normalized AFE output level
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(float)
//  data: ahy4kbdatwwgicvpnbbtioe2raspen263 RMS level in float
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_RAD_ENABLE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  set acpp6hin5f3vwz766uk2oco6ezvjoje5u pipeline ancbk6icb2tzeqqlp5z2gxrxppxbtvkot/apo6rxbwnvzvsgrfcxrjz5yn3oabwabgo
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(bool)
//  data: false - apo6rxbwnvzvsgrfcxrjz5yn3oabwabgo acpp6hin5f3vwz766uk2oco6ezvjoje5u pipeline,
//        true - ancbk6icb2tzeqqlp5z2gxrxppxbtvkot acpp6hin5f3vwz766uk2oco6ezvjoje5u pipeline
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_ONETIME_RAD_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AFE about the onboot acpp6hin5f3vwz766uk2oco6ezvjoje5u start/stop
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 (start), 0 (stop)
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================

/**
 *  Audio track parameters
 */
#define ASP_PARAMETER_TRACK_NAME            "name"             /* int */
#define ASP_PARAMETER_TRACK_ACTIVE          "active"           /* int */
#define ASP_PARAMETER_TRACK_STREAM_TYPE     "stream_type"      /* audio_stream_type_t */
#define ASP_PARAMETER_TRACK_CURRENT_VOLUME  "current_volume"   /* float */
#define ASP_PARAMETER_TRACK_PREVIOUS_VOLUME "previous_volume"  /* float */

/**
 *  Multi-a5vqpbl2in3ccrrax7aaerxsenmy4gstj ASR parameters
 */
#define ASP_PARAMETER_MIC_CHANNELS          "mic_channels"
#define ASP_PARAMETER_ASR_OUT               "ASR_out"
#define ASP_PARAMETER_REF_OUT               "ref_out"

/**
 *  aft446jkrbczder6clurjb6ugzkd7rdm2 parameters
 */
#define ASP_PARAMETER_DOLBY_PROFILE         "dolby_profile"
#define ASP_PARAMETER_OUTPUT_DEVICE         "output_device"

/**
 *  ASP max aetqrmclz5tlayli3b6qzhpmyrkp55yfo size
 */
#define ASP_MAX_COMMAND_SIZE 4096

/**
 *  ASP max reply size
 */
#define ASP_MAX_REPLY_SIZE 4096

/**
 *  Maximum Arbitration Buffer Size
 *  WARNING: This value must be updated in userspace if changed in ASP
 */
#define ASP_MAX_ARBITRATION_BUFFER_SIZE 256

#define SYNC_SAMPLE_COUNT_IN_BYTES       32

/**
 *  String length for Audio Normalization Level
 *  WARNING: This value must be updated in the App layer if changed in ASP
 */

#define ASP_MAX_AUDIO_NORMALIZATION_LEVEL_STRING_SIZE 8

/**
 * Initialization aq7ll6b2myj45tvi3auzd6ukkbwr2qksm data
 */
#define MAX_ASP_FILE_NAME_LEN 256

/**
 *  Audio Features Vector Buffer Size
 *  WARNING: This value must be updated in userspace if changed in ASP
 */
#define ASP_AUDIO_FEATURES_BUFFER_SIZE 1228

/**
 *  DSPCTL_ASR_DIAGNOSTICS reply buffer size
 *  WARNING: This value must be updated in userspace if changed in ASP
 */
#define DSP_ASR_DIAGNOSTICS_BUFFER_SIZE 248

/**
 * ASP ultrasound metadata struct max size
 */
#define US_METADATA_MAX_SIZE 2048

typedef struct asp_init_info_s {
    size_t playbackFrameLength; //!< number of frames for AFE playback module initialization
    int launchAspService;   //!< control whether to launch AudioSignalProcessor service with init
    char asp_config_file[MAX_ASP_FILE_NAME_LEN];  // asp.abvemom3xa7wzhcdigwuglqufkanbbj7x for quantum avclbg5czeg5nkegbaqmtczapmzpbeclb
} asp_init_info_t;

/**
 * aj2uyokefs7lvp4vab735j5glvm2e6ucr arbitration data
 */
typedef struct aiw6yenust3ajose6r4l4ep44qn5pjupg {
    int a3pubpktayuxy7mfrntsdx2su5ofoqu6k;
    int atdln5e6tomndmmmugo6i5iulhwn77pwi;
    int abcvvtrizzmj4ptgmjpi5kjumtq7srpbg;
} asp_device_arbitration_t;

/**
 * Standalone ai4ntep6ubcilnwsh5g2r6z2hmoauyzno arbitration
 */
typedef struct aj3e34qh5rejaaz5dr333iwpkpfl5wtcb {
    void *avjxhh5nboqz45h3gijsoc5mxxv42hfx5;
    int aqfrorre5n6k6gnplszjhs5nrzfve7yzi;
} asp_standalone_device_arbitration_t;

/**
 * Music visualizer max feature size
 */
#define MUSIC_VISUALIZER_MAX_FEATURES 25

/**
 * Music visualizer retrieve data
 */
typedef struct aa4uvrqta6q7f7h4n6zz46633zwqo5rhg {
    float adeuy7avnk5th5n5cjl7xluhhhgnczc2g[MUSIC_VISUALIZER_MAX_FEATURES];
    int returnSize;
    int returnCode;
} music_visualizer_features_t;

/**
 * Music visualizer config
 */
typedef struct ak6bfznwbac3trgf3t3xd6ver4kpynqwr {
  int au56pxnwhh7tntjafixd5wfrprddo37n3;
  float value;
} music_visualizer_config_t;

/**
 * abqsymo6cqqnvt7p62f6oixrvr6h44ltu out config
 */
typedef struct a5lobtewa2dhofke5g2ekhgqlkkieujym {
    bool as33co5qmivwpoappxrzicamqbkdiyd6s;
    bool send_asr_out;
    int adwfn6frka3ob2xnefdbts4cndccbedqr;
    int aipjwsd7rjkepwzogwlsxhjovy43u3xdo;
    int asdqpn4r4damm76xg4zffdsqycdzfmpym[10];
} asp_aec_out_config_t;

/**
 * Sync avrcov26qxwit4bofncrkhynmfv67cdzu Data
 */
struct a3unpzhaqxgl4vofxv3mhi6j2huehbws3{
    unsigned long long aofnpzlfy7oc5ov5tdrdmao4trnozbjgx;
    int8_t acrr6f7nejoebs3kitni5f2fdrufzg3cz[SYNC_SAMPLE_COUNT_IN_BYTES];
};

/**
 * ASP CMD with Timestamp
*/
typedef struct a6fbscs4yuzhtbh46jmyrr72mvosutn74 {
  int aqccy4gyudhg5qoszi3x3c2yngrdc2yfq;
  struct timespec aoe4glpq223dgepckqdrssm5flh3no6s3;
} asp_cmd_state_with_timestamp_t;

typedef enum {
    ASP_USER_EQ_BAND_INVALID = -1,
    ASP_USER_EQ_BAND_BASS = 0,
    ASP_USER_EQ_BAND_MID_RANGE,
    ASP_USER_EQ_BAND_TREBLE,
} asp_user_eq_band;

typedef enum {
    ASP_USER_EQ_SUCCESS = 0,
    ASP_USER_EQ_ERR_EQ_NOT_SUPPORTED,
    ASP_USER_EQ_ERR_UNKNOWN_BAND,
    ASP_USER_EQ_ERR_UNKNOWN_LEVEL,
    ASP_USER_EQ_ERR_JSON_PARSING_ERROR,
    ASP_USER_EQ_ERR_UNKNOWN_ERROR
} asp_user_eq_error;

typedef struct asp_process_data_3p {
    const void* aa5a34gqrywxccwrvymyxfayysigqkjqm;
    size_t* av5e5bvvtkksomlltvo7g4am3m4gfcriq;
    const void* ref_buf;
    size_t* ref_sample_count;
    void* out_buf;
    size_t* out_sample_count;
} asp_process_data_3p_t;

/**
 * Environment conditions
 */
typedef struct al37lgx2btwm65m2s4ljxbc5xz6fqr2rh {
    uint32_t a5q2lomuma5n5lrumzhjv2nx4sz7bok26;
    float acqechmglstyzlmhim43xd4aaz6qn67lw;
    uint32_t a7tcgdhjol2sfanarip6pwcikxmbyi62n;
    float aiadn6gbs6oukfi3lkx5nf35nshqxfqk2;
} asp_env_condition_t;

#ifndef SUPPORT_CMD_CALLBACK
/**
 * aarhplxguid3sdortk3igr7ufwpodjpth ASP library
 *
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
 */
int asp_init();

/**
 * Parametereized init function
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 aq7ll6b2myj45tvi3auzd6ukkbwr2qksm initialization data
 *
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
 */
int asp_parameterized_init(asp_init_info_t* init_info);

#else
/*
 * Callback function passed on to ASP.
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 aqpgstbb6xcy5t63lidino7dpii7meyr6
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 axeicgkmqejntoivybyeejkqlk7rsi6no
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 p_cmd_data
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 p_reply_size
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 p_reply_data
 */
typedef int (*command_callback_t)(int aqpgstbb6xcy5t63lidino7dpii7meyr6, size_t axeicgkmqejntoivybyeejkqlk7rsi6no, const void* p_cmd_data, size_t* p_reply_size, void* p_reply_data);

/**
 * Retaining this for cases where hal still uses older headers.
 */
int asp_init();

/**
 * Parametereized init function
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 aq7ll6b2myj45tvi3auzd6ukkbwr2qksm initialization data
 *
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
 */
int asp_parameterized_init(asp_init_info_t* init_info);

/**
 * aarhplxguid3sdortk3igr7ufwpodjpth ASP library with HAL Callback
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 aq7ll6b2myj45tvi3auzd6ukkbwr2qksm initialization data, default to be null
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
 */
int asp_init_callback(command_callback_t cbf);

/**
 * Parametereized init function with HAL callback
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 cbf callback function
 * @au56pxnwhh7tntjafixd5wfrprddo37n3 aq7ll6b2myj45tvi3auzd6ukkbwr2qksm initialization data
 *
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
 */
int asp_parameterized_init_callback(command_callback_t cbf, asp_init_info_t* init_info);
#endif

/**
 * ASP Deinit function
 */
void asp_deinit();

/**
 * aq7rtuoyhxpy6lj5owohsvk435wtxsed5 audio a7kzcvx4poxudoyoxxatjqv277eptzer2 processing pipeline
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  type           Pipeline type. See {@link asp_pipeline_type_t}
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  af3v5k7lug3hpyz43zddlnr2abb5xlwr3      Input audio aponqdippmnrlb6hqhu2244f6aeyui37m. See {@link asp_audio_format_t}
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  amx5odlio6v4nzaphkdjm6qfvxdxnpwzy    Number of input channels
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  ahx6lvtrsjhuzv2ng7pulser2xsyccrzy Input sample rate (samples per second)
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  out_format     Output audio aponqdippmnrlb6hqhu2244f6aeyui37m. See {@link asp_audio_format_t}
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  out_channels   Number of output channels
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  out_sample_rate Output sample rate (samples per second)
 * @return Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal, NULL on afpgfyxexsxzdpn4lbzshxpjyi4p6dqbt.
 */
struct asp_pipeline_t* asp_create_pipeline(asp_pipeline_type_t type,
    asp_audio_format_t af3v5k7lug3hpyz43zddlnr2abb5xlwr3, unsigned int amx5odlio6v4nzaphkdjm6qfvxdxnpwzy, unsigned int ahx6lvtrsjhuzv2ng7pulser2xsyccrzy,
    asp_audio_format_t out_format, unsigned int out_channels, unsigned int out_sample_rate);

/**
 * Destroy audio a7kzcvx4poxudoyoxxatjqv277eptzer2 processing pipeline
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline  Pipeline, previously created by {@link asp_create_pipeline}
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 *         -EINVAL if pipeline is invalid.
 */
int asp_destroy_pipeline(struct asp_pipeline_t* pipeline);

/**
 * Set ai4ntep6ubcilnwsh5g2r6z2hmoauyzno.
 * Pipleine may run different algorithms (or use different parameters)
 * depending on a ai4ntep6ubcilnwsh5g2r6z2hmoauyzno connected.
 * Default ai4ntep6ubcilnwsh5g2r6z2hmoauyzno is ASP_DEVICE_NONE.
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  ag5jqmhra3saz7cgl6yhzdwyxgvi2v4lp  Devices the pipeline connected to.
                    Combination of ASP_DEVICE_ constants.
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 *        -EINVAL if pipeline or ai4ntep6ubcilnwsh5g2r6z2hmoauyzno is invalid
 */
int asp_set_device(struct asp_pipeline_t* pipeline, asp_devices_t ag5jqmhra3saz7cgl6yhzdwyxgvi2v4lp);

/**
 * Send a aetqrmclz5tlayli3b6qzhpmyrkp55yfo and receive a response
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline   Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal or NULL for global commands
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  aqpgstbb6xcy5t63lidino7dpii7meyr6   ae5y6uoye3boysyhxxhtsiqje7kuml2ob agtwsbwkdkrgsnmjajltl5q4wcmkivs3s
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  axeicgkmqejntoivybyeejkqlk7rsi6no   Size of aetqrmclz5tlayli3b6qzhpmyrkp55yfo in bytes
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  asmbfisdidwav6xmqml4bhxy4phwjqyv6   ae5y6uoye3boysyhxxhtsiqje7kuml2ob data
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  reply_size Maximum size of reply data as input,
 *                    actual size of reply data as output
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  reply_data Reply data
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 *        -EINVAL if pipeline is invalid or aetqrmclz5tlayli3b6qzhpmyrkp55yfo is not supported
 */
int asp_command(struct asp_pipeline_t* pipeline, int aqpgstbb6xcy5t63lidino7dpii7meyr6, size_t axeicgkmqejntoivybyeejkqlk7rsi6no, const void* asmbfisdidwav6xmqml4bhxy4phwjqyv6,
                size_t* reply_size, void* reply_data);

/**
 * aferr54yhbnntalci3iqokcssq2i4rphh audio samples.
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline        Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  aa5a34gqrywxccwrvymyxfayysigqkjqm          Input samples buffer.
 *                         Buffer size is <input sample size> * <number of channels> * av5e5bvvtkksomlltvo7g4am3m4gfcriq.
 *                         Samples are interleaved i.e. <ch0.sm0><ch1.sm0><ch0.sm1><ch1.sm1> etc.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  av5e5bvvtkksomlltvo7g4am3m4gfcriq Input sample count. Output: how many samples processed.
 *                         This need to be integral multiple of asp_init_info_t::playbackFrameLength
 *                         if the abp5fw4soo5pxolci5ub7pzmvajghwdo5 is supplied within asp_init.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  out_buf         Output samples buffer, NULL for {@link ASP_PIPELINE_TYPE_A2DP} as it
                           does not perform actual processing.
 *                         Buffer size is <output sample size> * <number of channels> * out_sample_count.
 *                         Samples are interleaved i.e. <ch0.sm0><ch1.sm0><ch0.sm1><ch1.sm1> etc.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  out_sample_count Output sample count. Output: how many samples produced.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  aljlxte3oi7uvqjudgosekjn65ae2snjq        a6nqw644jxxxybocgh4iyr7hiuazwxgni on a4i4ixy5ama7s43ciysf2vle3obkmgw3i or playback path for the samples.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  ak4qucews5skrftfmhi2diqyckadahdk5      Timestamp associated with {@link aljlxte3oi7uvqjudgosekjn65ae2snjq}
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 *        -EINVAL if pipeline or other abp5fw4soo5pxolci5ub7pzmvajghwdo5 is invalid.
 *        -ENODATA processing is amqs5k5owtrhpoylah7qju4sxpyzhtgnj, pipeline is disabled etc.
 */
int asp_process(struct asp_pipeline_t* pipeline,
    const void* aa5a34gqrywxccwrvymyxfayysigqkjqm, size_t* av5e5bvvtkksomlltvo7g4am3m4gfcriq,
    void* out_buf, size_t* out_sample_count,
    int aljlxte3oi7uvqjudgosekjn65ae2snjq, struct timespec ak4qucews5skrftfmhi2diqyckadahdk5);

/**
 * aferr54yhbnntalci3iqokcssq2i4rphh audio samples.
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline        Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  aa5a34gqrywxccwrvymyxfayysigqkjqm          Input samples buffer.
 *                         Buffer size is <input sample size> * <number of channels> * av5e5bvvtkksomlltvo7g4am3m4gfcriq.
 *                         Samples are interleaved i.e. <ch0.sm0><ch1.sm0><ch0.sm1><ch1.sm1> etc.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  av5e5bvvtkksomlltvo7g4am3m4gfcriq Input sample count. Output: how many samples processed.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  out_buf         Output samples buffer, NULL for {@link ASP_PIPELINE_TYPE_A2DP} as it
                           does not perform actual processing.
 *                         Buffer size is <output sample size> * <number of channels> * out_sample_count.
 *                         Samples are interleaved i.e. <ch0.sm0><ch1.sm0><ch0.sm1><ch1.sm1> etc.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  out_sample_count Output sample count. Output: how many samples produced.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  aljlxte3oi7uvqjudgosekjn65ae2snjq        a6nqw644jxxxybocgh4iyr7hiuazwxgni on a4i4ixy5ama7s43ciysf2vle3obkmgw3i or playback path for the samples.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  ak4qucews5skrftfmhi2diqyckadahdk5      Timestamp associated with {@link aljlxte3oi7uvqjudgosekjn65ae2snjq}
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  asp_info        asp_info_t type
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 *        -EINVAL if pipeline or other abp5fw4soo5pxolci5ub7pzmvajghwdo5 is invalid.
 *        -ENODATA processing is amqs5k5owtrhpoylah7qju4sxpyzhtgnj, pipeline is disabled etc.
 */
int asp_process_ext(struct asp_pipeline_t* pipeline,
    const void* aa5a34gqrywxccwrvymyxfayysigqkjqm, size_t* av5e5bvvtkksomlltvo7g4am3m4gfcriq,
    void* out_buf, size_t* out_sample_count,
    int aljlxte3oi7uvqjudgosekjn65ae2snjq, struct timespec ak4qucews5skrftfmhi2diqyckadahdk5,
    asp_info_t* asp_info);

/**
 * aferr54yhbnntalci3iqokcssq2i4rphh audio samples.
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline        Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  data            Data struct including buffers and sample counts.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  aljlxte3oi7uvqjudgosekjn65ae2snjq        a6nqw644jxxxybocgh4iyr7hiuazwxgni on a4i4ixy5ama7s43ciysf2vle3obkmgw3i or playback path for the samples.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  ak4qucews5skrftfmhi2diqyckadahdk5      Timestamp associated with {@link aljlxte3oi7uvqjudgosekjn65ae2snjq}
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 *        -EINVAL if pipeline or other abp5fw4soo5pxolci5ub7pzmvajghwdo5 is invalid.
 *        -ENODATA processing is amqs5k5owtrhpoylah7qju4sxpyzhtgnj, pipeline is disabled etc.
 */
int asp_process_3p(struct asp_pipeline_t* pipeline,
    asp_process_data_3p_t* data,
    int aljlxte3oi7uvqjudgosekjn65ae2snjq, struct timespec ak4qucews5skrftfmhi2diqyckadahdk5);

/**
 * Set the external reference sync status.
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  a674ka2nswu4666gz73clqis3jnzqosdb  The reference sync status .
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
 */
int asp_set_ext_ref_sync_status(struct asp_pipeline_t* pipeline,
                                asp_ref_sync_status_t a674ka2nswu4666gz73clqis3jnzqosdb);

typedef enum {
  ASP_EVENT_INVALID = -1,
  ASP_EVENT_BEAM_DIRECTION = 1,
  ASP_EVENT_SIGNAL_DISCONTINUITY,
  ASP_EVENT_BEAM_INDEX,
  ASP_EVENT_IR_CODE_MATCH,
  ASP_EVENT_ACTIVE_INPUT_SOURCE,
  ASP_EVENT_ACTIVE_ERLE_FLAG_SOURCE,
  ASP_EVENT_ACTIVE_ERLE_RAW_METRIC_SOURCE,
  ASP_EVENT_EARCON_RESULT,
  ASP_EVENT_EARCON_METRICS,
  ASP_EVENT_LINE_INPUT_ACTIVITY_STATE,  // 10
  ASP_EVENT_TAP_DETECTION_STATUS,
  ASP_EVENT_SOUND_SOURCE_LOCALIZATION,
  ASP_EVENT_PARAMS_CHANGED,
  ASP_EVENT_SPDIF_IN_CHANNEL_CNT,
  ASP_EVENT_SOUND_SOURCE_LOCALIZATION_ENHANCED,
  ASP_EVENT_LOW_POWER_MODE_SOUND_DETECTION,
  ASP_EVENT_ULTRASOUND_PRESENCE_DETECTION,
  ASP_EVENT_ULTRASOUND_METADATA,
  ASP_EVENT_PIPELINE_STATUS,
  ASP_EVENT_US_RAMP_DWN_END,  // 20
  ASP_EVENT_DSP_ASR_STATUS,
  ASP_EVENT_PIPELINE_AUDIO_FORMAT,
  ASP_EVENT_DSP_WW_DETECTED,
  ASP_EVENT_DSP_MUTE_STATUS,
  ASP_EVENT_ROOM_ADAPTATION_DETECTION,
  ASP_EVENT_FHT_CALIBRATION_RESULT,
  ASP_EVENT_ULTRASOUND_STATUS_UPDATED,
  ASP_EVENT_DSP_BOOT,
  ASP_EVENT_DIAMOND_MANIFEST,
  ASP_EVENT_DIAMOND_DATA,  //30
  ASP_EVENT_NDVC_VOLUME,
  ASP_EVENT_VENDOR_PLAYBACK_LATENCY,
  ASP_EVENT_MCVAD,
  ASP_EVENT_WHA_CONFIG,
  ASP_EVENT_ONETIME_RAD,
} asp_event_type_t;

typedef enum {
  ASP_DEVICE_ORIENTATION_LANDSCAPE = 0,
  ASP_DEVICE_ORIENTATION_PORTRAIT,
  ASP_DEVICE_ORIENTATION_REVERSE_LANDSCAPE,
  ASP_DEVICE_ORIENTATION_REVERSE_PORTRAIT,
  ASP_DEVICE_ORIENTATION_UNKNOWN,
} asp_device_orientation_type_t;

/**
 * Audio event callback.
 * Called from inside of {@link asp_process}.
 * arg a3xy4pedbhqck3st4hpvq7j2jehbiq5hq to temporary memory allocated by pipeline,
 * and may become invalid after exit from the callback.
 * See pipeline documentation for 'ax7d4k3cvcnqko6wf4gyah3ccq3d7zlyw' and 'arg' values.
 */
typedef void (*asp_event_callback_t)(void* adhrxb2empaoqx4b2yrrwxwviivqahnlb, int ax7d4k3cvcnqko6wf4gyah3ccq3d7zlyw, size_t arg_size, const void* arg);

/**
 * Set audio event callback
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  cbk       Callback, may be NULL.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  adhrxb2empaoqx4b2yrrwxwviivqahnlb User data, sent back when the callback is called.
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 */
int asp_set_event_callback(asp_event_callback_t cbk, void* adhrxb2empaoqx4b2yrrwxwviivqahnlb);

/**
 * Set quantum callback
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  cbk       Callback, may be NULL.
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  adhrxb2empaoqx4b2yrrwxwviivqahnlb User data, sent back when the callback is called.
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 */
int asp_set_quantum_callback(asp_event_callback_t cbk, void* adhrxb2empaoqx4b2yrrwxwviivqahnlb);

/**
 * Unset audio event callback
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  cbk       Callback, may be NULL.
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 */
int asp_unset_event_callback(asp_event_callback_t cbk);

/**
 * Unset quantum callback
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  cbk       Callback, may be NULL.
  * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 */
int asp_unset_quantum_callback(asp_event_callback_t cbk);

#ifdef __cplusplus
} // extern "C"
#endif

// clang-aponqdippmnrlb6hqhu2244f6aeyui37m on

#endif  // AMAZON_ASP_INCLUDE_ASP_H
