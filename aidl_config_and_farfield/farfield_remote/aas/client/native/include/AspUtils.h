/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifndef ASPUTILS_H
#define ASPUTILS_H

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
} aas_cmd_type_t;

//==================================================================================================
// command: ASP_CMD_NOTIFY_PLAYBACK_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the playback status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_TTS_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the TTS status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_VOLUME_ATTENUATED
//--------------------------------------------------------------------------------------------------
// description:
//   Deprecated API
//==================================================================================================
// command: ASP_CMD_NOTIFY_VOIP_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the VoIP mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - in VoiP mode, 0 - not in VoIP mode
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_MIC_MUTED
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the Mic muted stataus
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - muted, 0 - unmuted
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_CURRENT_VOLUME
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the current volume
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: volume in percentage
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_REQUEST_ARBITRATION_DATA
//--------------------------------------------------------------------------------------------------
// description:
//   Deprecated API
//==================================================================================================
// command: ASP_CMD_REQUEST_PROCESSING_DELAY
//--------------------------------------------------------------------------------------------------
// description:
//  Request latest audio HAL processing delay for a given pipeline
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: pipeline number in native byte order.
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: Latest frame's delay for given pipeline
//==================================================================================================
// command: ASP_CMD_NOTIFY_WHA_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the wha mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: wha mode
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_ALARM_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the ALARM status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_ACTUAL_VOLUME_DB
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about speaker actual volume dB
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: speaker volume dB value
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_SPEAKER_POWER_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about speaker power mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: Speaker power mode ( 0 = Low, 1 = Medium, 2 = High)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_VOICE_MESSAGING_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about voice message mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - enabled, 0 - disabled
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_MUSIC_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the music playback status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_ASR_STREAM_STOPPED
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE the ASR stream is closed
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_ASR_STREAM_ERROR
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE the ASR stream failed to open
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_ARBITRATION_RESET
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE to reset arbitration
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_ARBITRATION_CALCULATE
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE to calculate device arbitration according to provided frames
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(asp_standalone_device_arbitration_t)
//  data: standalone device arbitration data
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_EARCON_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the Earcon Player status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_PARAMETERS
//--------------------------------------------------------------------------------------------------
// description:
//  Deprecated API
//==================================================================================================
// command: ASP_CMD_AFE_DATA_CAPTURE
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about data capture state
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - capturing, 0 - not capturing
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_USER_EQ_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about all the bands and the level. Sends down a JSON string
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: char*
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: int
//  data: asp_user_eq_error
//==================================================================================================
// command: ASP_CMD_REQUEST_ARBITRATION_JSON_LENGTH
//--------------------------------------------------------------------------------------------------
// description:
//   Deprecated API
//==================================================================================================
// command: ASP_CMD_REQUEST_ARBITRATION_JSON
//--------------------------------------------------------------------------------------------------
// description:
//  Request device arbitration JSON data from AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: int
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: ASP_MAX_ARBITRATION_BUFFER_SIZE
//  data: char buffer
//==================================================================================================
// command: ASP_CMD_NOTIFY_WHA_CLUSTER_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the wha cluster channel configuration information
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: wha cluster configuration info
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//=================================================================================================
// command: ASP_CMD_SET_WHA_LOCAL_REQUEST
//--------------------------------------------------------------------------------------------------
// description:
//  Request AFE about the wha local channel request configuration information
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: request for ASP to execute
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//=================================================================================================
// command: ASP_CMD_GET_WHA_LOCAL_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  Get current local audio channel configuration from AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: local audio channel configuration info
//==================================================================================================
// command: ASP_CMD_RELOAD_CFG
//--------------------------------------------------------------------------------------------------
// description:
//   Deprecated API
//==================================================================================================
// command: ASP_CMD_ADJUST_USER_EQ_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  Parse the JSON string and send the information to AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: char*
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: int
//  data: asp_user_eq_error
//==================================================================================================
// command: ASP_CMD_GET_USER_EQ_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  Send a JSON string back to app with the current User Eq settings
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: char*
//==================================================================================================
// command: ASP_CMD_RESET_USER_EQ
//--------------------------------------------------------------------------------------------------
// description:
//  Parse which bands the User Eq should be reset for
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: char*
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: int
//  data: asp_user_eq_error
//==================================================================================================
// command: ASP_CMD_NOTIFY_HALT_ASR_PROCESSING
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE to halt ASR processing
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - halt, 0 - stop halting
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_REQUEST_ERLE_WW_SUPPRESSION
//--------------------------------------------------------------------------------------------------
// description:
//  Provides the ERLE WW suppression decision for the given start/end seqNum
//  indexes
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(unsigned long long)*2
//  data: unsigned long long [2]
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: ASP_MAX_ARBITRATION_BUFFER_SIZE
//  data: char buffer
//==================================================================================================
// command: ASP_CMD_REQUEST_SYNCFRAME
//--------------------------------------------------------------------------------------------------
// description:
//  Provides Sync frame with seqNum and the corresponding audio frames
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(SyncFrameData)
//  data: SyncFrameData
//==================================================================================================
// command: ASP_CMD_REQUEST_AUDIMATON_LATENCY
//--------------------------------------------------------------------------------------------------
// description:
//  Request playback latency due to Audimaton algorithm
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)*2
//  data: [Audimation latency in number of samples|Playback Sample Rate]
//==================================================================================================
// command: ASP_CMD_SET_AUDIO_NORMALIZATION_LEVEL
//--------------------------------------------------------------------------------------------------
// description:
//  Set audio normalization level
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: "OFF" - no effect, "LOW" - AVL type music, "HIGH" - AVL type speech
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_EARCON_STARTED
//--------------------------------------------------------------------------------------------------
// description:
//  Notify ASP that Earcon playback has started. AFE will start DNN Earcon
//  detection
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_CROSSOVER_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  set crossover frequency requests.  It can be multiple frequencies, and this
//  API is currently only used in Tuple (WHA) use case only
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: a JSON string which contains crossover frequency info such as:
//  frequency, order, band, etc
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_VOLUME_CURVE
//--------------------------------------------------------------------------------------------------
// description:
//  set WHA tuple volume curve. This API is currently only used in Tuple (WHA) use case only
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: a JSON string which contains volume curve info such as:
//  num_volume_curves, config, stream_type, Gains
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_STEREO_BALANCE
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE to set the left and right channel gains, corresponding to a new
//  stereo balance
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: balance, an integer between -100 and +100 (inclusive). -ve value
//  reduces right channel
//        while +ve value reduces left channel
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: actual balance applied, integer between -100 and +100 (inclusive).
//==================================================================================================
// command: ASP_CMD_SET_SUBWOOFER_RELATIVE_GAIN
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about boosting or reducing the volume of subwoofer relative to
//  main volume
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: percentage, an integer between 0 and +100 (inclusive).
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: actual relative gain applied, integer between 0 and +100 (inclusive).
//==================================================================================================
// command: ASP_CMD_RESET_AUDIO_CONTROLS
//--------------------------------------------------------------------------------------------------
// description:
//  Reset all audio controls to their default values
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_AUDIO_CONTROLS_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  Get audio controls config
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: JSON string for all audio controls settings
//==================================================================================================
// command: ASP_CMD_GET_STEREO_BALANCE
//--------------------------------------------------------------------------------------------------
// description:
//  Get L-R balance position
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: size of integer
//  data: integer
//==================================================================================================
// command: ASP_CMD_GET_SUBWOOFER_RELATIVE_GAIN
//--------------------------------------------------------------------------------------------------
// description:
//  Get the subwoofer relative gain
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: actual relative gain applied, integer between 0 and +100 (inclusive).
//==================================================================================================
// command: ASP_CMD_GET_CROSSOVER_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  Get crossover config
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: JSON string for crossover config
//==================================================================================================
// command: ASP_CMD_SET_AEC_OUT_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE on the AEC out config
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(asp_aec_out_config_t)
//  data: pointer to asp_aec_out_config_t
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: NULL
//==================================================================================================
// command: ASP_CMD_GET_RCA_IN_LEVEL
//--------------------------------------------------------------------------------------------------
// description:
//  Get the RCA In analog level
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: an integer indicating the line level (1: consumer level, 0:
//  professional level)
//==================================================================================================
// command: ASP_CMD_SET_RCA_IN_LEVEL
//--------------------------------------------------------------------------------------------------
// description:
//  Route the RCA In analog level to AudioHAL
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: an integer indicating the line level (1: consumer level, 0:
//  professional level)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_DOLBY_PROFILE
//--------------------------------------------------------------------------------------------------
// description:
//  Set dolby profile. This command is for android devices only.
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: a string includes dolby_profile and output_device type
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_ACTUAL_PLAYBACK_ACTIVE_DEVICE
//--------------------------------------------------------------------------------------------------
// description:
//  Notify Actual active playback device when dual mode audio feature is enabled
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: an integer indicating the actual active playback device
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_EARCON_UUID
//--------------------------------------------------------------------------------------------------
// description:
//  Set the unique identifier for the current instance of earcon played. This
//  will help in associating each earcon playback with its detection metrics.
//--------------------------------------------------------------------------------------------------
// command format:
//  size: string length
//  data: string
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_BATTERY_VOLTAGE
//--------------------------------------------------------------------------------------------------
// description:
//  Notify the battery voltage level
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: an integer indicating the battery voltage level
//        between 0 (fully discharged) and 100 (fully charged)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_ALARM_STATUS_WITH_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the ALARM status with timestamp for Tap detection
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(asp_cmd_state_with_timestamp_t)
//  data: 1 - playing, 0 - not playing; timestamp data
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_MUSIC_ALARM_STATUS_WITH_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the Music ALARM status with timestamp for tap detection
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(asp_cmd_state_with_timestamp_t)
//  data: 1 - playing, 0 - not playing; timestamp data
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_SCREEN_PRESSED_STATUS_WITH_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the screen pressed status with timestamp to avoid tap
//  detection false alert
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(asp_cmd_state_with_timestamp_t)
//  data: 1 - pressed, 0 - released; timestamp data
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_BUTTON_PRESSED_STATUS_WITH_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the button pressed status with timestamp to avoid tap
//  detection false alert
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(asp_cmd_state_with_timestamp_t)
//  data: 1 - pressed, 0 - released; timestamp data
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_ACTIVE_INPUT_SOURCE
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the active input device
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: active input source type
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_START_CAPTURE
//--------------------------------------------------------------------------------------------------
// description:
//  start data capture for given pipeline
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 5 * sizeof(int)
//  data: int[0] - pipeline id
//        int[1] - file descriptor for input signal
//        int[2] - file descriptor for output signal
//        int[3] - file descriptor for reference signal
//        int[4] - file descriptor for aec signal
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_STOP_CAPTURE
//--------------------------------------------------------------------------------------------------
// description:
//  stop data capture for given pipeline
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: pipeline id
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_START_IR_CODE_DETECTION
//--------------------------------------------------------------------------------------------------
// description:
//   Deprecated API
//==================================================================================================
// command: ASP_CMD_SET_ON_WAKEWORD_MODEL_CHANGED
//--------------------------------------------------------------------------------------------------
// description:
//  set wakeword model changed info
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: a string of wakeword model
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: a string of current language
//==================================================================================================
// command: ASP_CMD_SET_AUDIO_NORMALIZATION_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the audio normalization on/off
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: audio normalization config JSON string
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_SPEECH_ENHANCEMENT_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the speech enhancement on/off
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: speech enhancement config JSON string
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_UPMIXING_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  Inform proxy hal/AFE about upmix on/off
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: upmix config JSON string
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_AUDIO_NORMALIZATION_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
// get Audio Normalization Json config
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: json length
//  data: json format
//==================================================================================================
// command: ASP_CMD_GET_SPEECH_ENHANCEMENT_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  get Audio SpeechEnhancement Json config
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: json format length
//  data: json format
//==================================================================================================
// command: ASP_CMD_GET_UPMIXING_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  get Audio Upmix Json config
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: json format length
//  data: json format
//==================================================================================================
// command: ASP_CMD_SET_WHA_CLUSTER_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  set Wha Cluster Info with Json format
//--------------------------------------------------------------------------------------------------
// command format:
//  size: json format length
//  data: json format
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_TAP_DETECTOR_STATE
//--------------------------------------------------------------------------------------------------
// description:
//  set tap detector state and type
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: json string of type detector state and type
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_FLASH_BRIEFING_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  notify flash briefing state to on or off
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - on, 0 - off
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_LINE_IN_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Reporting line in status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(asp_metrics_line_in_status_t)
//  type: asp_line_in_type_t
//  format: asp_line_in_format_supported_t
//  status: asp_line_input_status_t
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_SPDIF_IN_CHANNEL_CNT
//--------------------------------------------------------------------------------------------------
// description:
//  Reporting spdif in channel count
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: channel count
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_SOURCE_METADATA
//--------------------------------------------------------------------------------------------------
// description:
//  Get playback stream info
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(asp_source_metadata)
//  data: metadata in structure asp_source_metadata
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_VOIP_CONFIG
//--------------------------------------------------------------------------------------------------
// description:
//  Set VOIP config
//--------------------------------------------------------------------------------------------------
// command format:
//  size: N * sizeof(int)
//  data byte 0: VOIP Parameter ID
//  data byte 1: bypass
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_MOTION_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  Set Motion and Tilt info from Smart Motion
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(struct MotionInfo)
//  data: Motion and Tilt info as per structure struct MotionInfo
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_ULTRASOUND_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Set ultrasound mode to dsp
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - on, 0 - off
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_WAKEWORD_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Notify DSP whether ww agent detect wake word or not
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - detect wake word, 0 - doesn't detect wake word
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_LOW_POWER_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Notify DSP AP in LPM or not
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - low power mode, 0 - none low power mode
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_AFE_VERSION
//--------------------------------------------------------------------------------------------------
// description:
//  Get AFE version string
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: ASP_MAX_COMMAND_SIZE
//  data: string
//==================================================================================================
// command: ASP_CMD_GET_ULTRASOUND_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Get ultrasound mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: An integer indicates current ultrasound mode
//==================================================================================================
// command: ASP_CMD_GET_ULTRASOUND_METADATA
//--------------------------------------------------------------------------------------------------
// description:
//  Get ultrasound metadata
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int) or 2 * sizeof(int)
//  data: int[0] - sequence number
//        int[1] - number of baseband preroll samples (optional on puffin)
//--------------------------------------------------------------------------------------------------
// reply format:
//  replies different format for different platforms
//  FOS:
//   size: ULTRASOUND_METADATA_SIZE
//   data: ultrasound_metadata_t
//  Puffin/Vega:
//   size: 0
//   data: N/A
//==================================================================================================
// command: ASP_CMD_SET_US_RAMP_DWN_END
//--------------------------------------------------------------------------------------------------
// description:
//  Set ultrasound ramp down end
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_CHARGING_STATE
//--------------------------------------------------------------------------------------------------
// description:
//  Set device cable charging state
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - cable charging on, 0 - not charging
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_DOCKING_STATE
//--------------------------------------------------------------------------------------------------
// description:
//  Set device wireless charging state
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - wireless charging on, 0 - not charging
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_DEVICE_HELD_STATE
//--------------------------------------------------------------------------------------------------
// description:
//  Set device handheld and orientation state
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: defined in Sensor_HmodState_t
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_FORCE_LOW_POWER_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Force DSP trigger LPM to AP
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 0 - Force High Power mode, 1 - Force Low Power mode, 2 - Disable Force Power mode
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_DSP_ASR_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Notfiy ASP DSP_ASR open/close status and ASP and report the event to app
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 0 - DSP ASR closed, 1 - DSP ASR open
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_CONTENT_TYPE
//--------------------------------------------------------------------------------------------------
// description:
//  Set audio content type
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: defined as audio_content_type_t in audio.h
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_ULTRASOUND_PARAMETER
//--------------------------------------------------------------------------------------------------
// description:
//  Inform DSP about the ultrasound parameter information
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: ultrasound parameter configuration info
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_ULTRASOUND_PARAMETER
//--------------------------------------------------------------------------------------------------
// description:
//  Get DSP ultrasound parameter information
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 4
//  data: ultrasound parameter id
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 4
//  data: ultrasound parameter value
//=================================================================================================
// command: ASP_CMD_GET_AUDIO_FORMAT
//--------------------------------------------------------------------------------------------------
// description:
//  Get audio format for a specific pipeline
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: pipeline id
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: JSON string for audio format of a specific pipeline
//==================================================================================================
// command: ASP_CMD_SET_ULTRASOUND_RANGE
//--------------------------------------------------------------------------------------------------
// description:
//  Set ultrasound range to dsp/AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 0 - low, 1 - med, 2 - high
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_ULTRASOUND_RANGE
//--------------------------------------------------------------------------------------------------
// description:
//  Get ultrasound range
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: An integer indicates current ultrasound range
//==================================================================================================
// command: ASP_CMD_SET_ULTRASOUND_SENSITIVITY
//--------------------------------------------------------------------------------------------------
// description:
//  Set ultrasound sensitivity to dsp/AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 0 - low, 1 - med, 2 - high
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_ULTRASOUND_SENSITIVITY
//--------------------------------------------------------------------------------------------------
// description:
//  Get ultrasound sensitivity
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: An integer indicates current ultrasound sensitivity
//==================================================================================================
// command: ASP_CMD_NOTIFY_ALEXA_LED_BRIGHTNESS
//--------------------------------------------------------------------------------------------------
// description:
//  Notfiy ASP Alexa RGB LED brightness
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 3 * sizeof(int)
//  data: DATA[1]: int32_t red_on_percent
//        DATA[2]: int32_t green_on_percent
//        DATA[3]: int32_t blue_on_percent
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_DSP_USE_MODEL
//--------------------------------------------------------------------------------------------------
// description:
//  Notify DSP which wakeword model to use
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: model id
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// command: ASP_CMD_NOTIFY_DSP_MODEL_DATA
//--------------------------------------------------------------------------------------------------
// description:
//  Send DSP wakeword model data
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: DATA[1] [0:15] (16 bits): model_id
//                [16:31] (16 bits): RESERVED
//        DATA[2] [0] (1 bit) : last_chunk
//                [1:7] (7 bits) : RESERVED
//                [8:15] (8 bits): chunk_count
//                [16:19] (4 bits): RESERVED
//                [20:31] (12 bits): this_chunk_size (in bytes)
//        DATA[3..(N-1)]: [binary payload - zero padded if this_chunk_size is not multiple of 4]
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: DATA[1] Error Code
//        DATA[2] CRC32 of the data transferred (only for last chunk)
//==================================================================================================
// command: ASP_CMD_NOTIFY_DSP_ULPWW_CONTROL
//--------------------------------------------------------------------------------------------------
// description:
//  Enable/disable DSP ULPWW capability to send DSPEVT_WWDETECTED events
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 0 - disable ULPWW, 1 - enbale ULPWW
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// command: ASP_CMD_GET_MIC_MUTE_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Get mic mute status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: 1 - muted, 0 - unmuted
//==================================================================================================
// command: ASP_CMD_NOTIFY_VOICE_VOLUME
//--------------------------------------------------------------------------------------------------
// description:
//  Notify AFE voice volume
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: voice volume
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_NOTIFY_DEVICE_ORIENTATION
//--------------------------------------------------------------------------------------------------
// description:
// Set device orientation (Landscape/Portrait/Reverse Landscape/Reverse Portrait)
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(asp_device_orientation_type_t)
//  data: asp_device_orientation_type_t
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// command: ASP_CMD_NOTIFY_ROOM_DETECTION_PLACEMENT
//--------------------------------------------------------------------------------------------------
// description:
//  Set Device placement based on output from RoomAdaptationDetection algorithm
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: AutoRADRoomDetMode
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// command: ASP_CMD_GET_DSP_TIMESTAMP
//--------------------------------------------------------------------------------------------------
// description:
// DSP/host timebase synchronization
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int64_t)
//  data: host timestamp
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 2*sizeof(int64_t)
//  data: DSP timestamp of the command reception
//        DSP timestamp of sending response
//==================================================================================================
// command: ASP_CMD_GET_AFE_PLAYBACK_LATENCY
//--------------------------------------------------------------------------------------------------
// description:
//  Get AFE playback latency in milliseconds
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(float)
//  data: a float indicating the AFE playback latency in milliseconds
//==================================================================================================
// command: ASP_CMD_SET_START_INJECTION
//--------------------------------------------------------------------------------------------------
// description:
//  Start audio injection into a specific pipeline
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int) * 6
//  data: int[0] - pipline id
//        int[1] - process bypass type
//        int[2] - File descriptor for input
//        int[3] - File descriptor for output
//        int[4] - File descriptor for reference
//        int[5] - File descriptor for AEC
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: NA
//==================================================================================================
// command: ASP_CMD_SET_STOP_INJECTION
//--------------------------------------------------------------------------------------------------
// description:
//  Stop the current audio injection
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: pipeline id
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: NA
//==================================================================================================
// command: ASP_CMD_SET_ROOM_EQ
//--------------------------------------------------------------------------------------------------
// description:
//  Set room EQ coefficients
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: room EQ index
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_AFE_DEBUG_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  Get AFE feature state/debug information
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: JSON string containing AFE features state information
//==================================================================================================
// command: ASP_CMD_REQUEST_AUDIO_FEATURES
//--------------------------------------------------------------------------------------------------
// description:
//  Request audio features data from AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: ASP_AUDIO_FEATURES_BUFFER_SIZE
//  data: char buffer
//==================================================================================================
// command: ASP_CMD_GET_MIC_RMS_LEVEL
//--------------------------------------------------------------------------------------------------
// description:
//  Get normalized AFE output level
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: a string of level
//==================================================================================================
// command: ASP_CMD_SET_EC_REF_DELAY
//--------------------------------------------------------------------------------------------------
// description:
//  Inform DSP about EC reference delay information
//--------------------------------------------------------------------------------------------------
// command format:
//  size : varies
//  data : json string of EC reference delay in ms
//--------------------------------------------------------------------------------------------------
// reply format:
//  size : 0
//  data : N/A
//==================================================================================================
// command: ASP_CMD_SET_MUSIC_AVL_ON_OFF
//--------------------------------------------------------------------------------------------------
// description:
//  Enable/Disable music content normalizaton by Audimaton
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 (enabled), 0 (disabled)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_WAKEWORD_METADATA
//--------------------------------------------------------------------------------------------------
// description:
//  Send wakeword metadata to AFE.
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies, depends on input
//  data: JSON string of wakeword metadata
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_JSON_MESSAGE
//--------------------------------------------------------------------------------------------------
// description:
//  TBD
//--------------------------------------------------------------------------------------------------
// command format:
//  size: TBD
//  data: TBD
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: TBD
//  data: TBD
//==================================================================================================
// command: ASP_CMD_SET_JSON_MESSAGE
//--------------------------------------------------------------------------------------------------
// description:
//  TBD
//--------------------------------------------------------------------------------------------------
// command format:
//  size: TBD
//  data: TBD
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: TBD
//  data: TBD
//==================================================================================================
// command: ASP_CMD_GET_PLAYBACK_POWER_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  Get audio playback signal power data from AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: string containing power data for each driver in an array format
//==================================================================================================
// command: ASP_CMD_SET_SFX_BYPASS
//--------------------------------------------------------------------------------------------------
// description:
//  Set Spatial Audio Processing bypass mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 (bypass), 0 (not bypass)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_SFX_SIDE_CONTENT_GAIN_IN_DB
//--------------------------------------------------------------------------------------------------
// description:
//  Set Spatial Audio Processing side content gain
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(float)
//  data: side content gain
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_SFX_ENABLE
//--------------------------------------------------------------------------------------------------
// description:
//  Set Spatial Audio Processing enable mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 (enable), 0 (disable)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_AFE_VOIP_CAPABILITY
//--------------------------------------------------------------------------------------------------
// description:
//  Get AFE voip capability
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(uint8_t)
//  data: voip enabled status
//==================================================================================================
// command: ASP_CMD_FORCE_AVL_CONTENT_TYPE
//--------------------------------------------------------------------------------------------------
// description:
//  Force a specified content type for testing Audimaton with audio files.
//  This bypasses any logic filtering of content flags in MPAF, forcing the
//  value passed by this command into the Audimaton algorithm.
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 0 (no effect), 1 (music), 2 (video), 3 (flash briefing)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_DSP_PGAGAIN
//--------------------------------------------------------------------------------------------------
// description:
//  Set DSP PGA Gain to DSP/AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: PGA gain in dB
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_DSP_AUDIO_METADATA_ENCODING_STATE
//--------------------------------------------------------------------------------------------------
// description:
//  Get DSP/AFE audio metadata encoding state
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int) * 2
//  data: DATA[1] - State: 1 - On, 0 - Off
//        DATA[2] - Version
//==================================================================================================
// command: ASP_CMD_SET_DSP_AUDIO_METADATA_ENCODING_STATE
//--------------------------------------------------------------------------------------------------
// description:
//  Set audio playback signal power data from AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int) * 2
//  data: DATA[1] - State: 1 - On, 0 - Off
//        DATA[2] - Version
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_DSP_ASR_PARM
//--------------------------------------------------------------------------------------------------
// description:
//  Get param for DSP/ASR lib
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: DATA[1] - param ID
//        DATA[2....] - param value
//==================================================================================================
// command: ASP_CMD_SET_DSP_ASR_PARM
//--------------------------------------------------------------------------------------------------
// description:
//  Set param for DSP/ASR lib
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: DATA[1] - param ID
//        DATA[2....] - param value
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_DSP_TAP_ENCODING_STATE
//--------------------------------------------------------------------------------------------------
// description:
//  Get DSP TAP encoding state
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int) * 2
//  data: DATA[1] - State: 1 - On, 0 - Off
//        DATA[2] - Version
//==================================================================================================
// command: ASP_CMD_SET_DSP_TAP_ENCODING_STATE
//--------------------------------------------------------------------------------------------------
// description:
//  Set DSP TAP encoding state
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int) * 2
//  data: DATA[1] - State: 1 - On, 0 - Off
//        DATA[2] - Version
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_DSP_TEST_EVENT
//--------------------------------------------------------------------------------------------------
// description:
//  Trigger a specific DSP event from DSP/AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: e.g. 3: DSP sends DSPEVT_LPMSD event
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: string containing power data for each driver in an array format
//==================================================================================================
// command: ASP_CMD_GET_DSP_WW_META
//--------------------------------------------------------------------------------------------------
// description:
//  Deprecated API
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: string containing power data for each driver in an array format
//==================================================================================================
// command: ASP_CMD_SET_DSP_PROFILER_START
//--------------------------------------------------------------------------------------------------
// description:
//  Start DSP profiler
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_DSP_PROFILER_STOP
//--------------------------------------------------------------------------------------------------
// description:
//  Stop DSP profiler
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_DSP_STRESS_TEST
//--------------------------------------------------------------------------------------------------
// description:
//  Set DSP stress test status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 0 - Disable, 1 - Enable
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_DSP_FORCE_AFE_BYPASS
//--------------------------------------------------------------------------------------------------
// description:
//  Force DSP AFE bypass mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 0 - not bypass, 1 - bypass
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_DSP_FORCE_DSP_CRASH
//--------------------------------------------------------------------------------------------------
// description:
//  Force DSP crash
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: crash cause
//        DSP_LOAD_VIOLATION = 0
//        DSP_STORE_VIOLATION = 1
//        DSP_INFINITE_LOOP = 2
//        DSP_STACK_OVERFLOW = 3
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_START_FHT_CALIBRATION_PHASE
//--------------------------------------------------------------------------------------------------
// description:
//  Start FHT calibration phase
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: json string of FHT info
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_STOP_FHT_CALIBRATION_PHASE
//--------------------------------------------------------------------------------------------------
// description:
//  Stop FHT calibration phase
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: phase id
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_LOCALIZATION_STIMULUS
//--------------------------------------------------------------------------------------------------
// description:
//  Set the stimulus used for FHT calibration
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: json string of localization stimulus
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_AED_STATUS
//--------------------------------------------------------------------------------------------------
// description:
//  Set AED state
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: AED status
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_PLAYBACK_TDM_CFG
//--------------------------------------------------------------------------------------------------
// description:
//  Set playback h/w loopback source
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 4 * sizeof(int)
//  data: DATA[0]: Playback TDM port number
//        DATA[1]: sample rate
//        DATA[2]: channel number
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: error code
//==================================================================================================
// command: ASP_CMD_GET_DSP_LPMSD_SUPPORT
//--------------------------------------------------------------------------------------------------
// description:
//  Get DSP LPMSD support status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: 0 - not supported, 1 - supported
//==================================================================================================
// command: ASP_CMD_SET_MIC_CALIBRATION
//--------------------------------------------------------------------------------------------------
// description:
//  Set customized mic calibration value to pipeline
//--------------------------------------------------------------------------------------------------
// command format:
//  size: number of mics * sizeof(int)
//  data: mic calibration data for each mic
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_DIAMOND_CTRL
//--------------------------------------------------------------------------------------------------
// description:
//  Set DSP DIAMOND proxy initialialization status
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 0 - Initialialize DIAMOND proxy on the DSP side
//        1 - De-initialialized DIAMOND proxy on the DSP side
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// command: ASP_CMD_SET_DIAMOND_ENDPOINT_CTRL
//--------------------------------------------------------------------------------------------------
// description:
//  Set the value of a DSP DIAMOND property according to endpoint's and property's ids
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 2 * sizeof(int) + sizeof(tu_diamond_ep_prop_value) [sizeof(tu_diamond_ep_prop_value) = 4]
//  data: int[0] - DIAMOND endpoint's unique_id to control
//        int[1] - ID of the property to be set
//        tu_diamond_ep_prop_value - property's new value
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: error_code
//==================================================================================================
// command: ASP_CMD_SET_LISTENING_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Inform AFE about the LISTENING_MODE (Utterance Start/End) stataus
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - Utterance Start, 0 - Utterance End
//==================================================================================================
// command: ASP_CMD_SET_NDVC_GAIN
//--------------------------------------------------------------------------------------------------
// description:
//  Set NDVC gain and simulated volume in AFE playback path
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 2 * sizeof(float)
//  data: int[0] - gain in dB
//        int[1] - volume (0-100)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_NDVC_SENSITIVITY
//--------------------------------------------------------------------------------------------------
// description:
//  Set NDVC sensitivity factor
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: sensitivity percentage value (0-100)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_NDVC_BYPASS
//--------------------------------------------------------------------------------------------------
// description:
//  Set NDVC bypass mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - set bypass, 0 - reset bypass
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_NDVC_FREEZE
//--------------------------------------------------------------------------------------------------
// description:
//  Set NDVC freeze mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - freeze, 0 - unfreeze
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_ASR_PATH_LATENCY
//--------------------------------------------------------------------------------------------------
// description:
//  Get ASR path latency in milliseconds
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(float)
//  data: a float indicating the ASR path latency in milliseconds
//==================================================================================================
// command: ASP_CMD_GET_ODE_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Get ODE mode value (0 off, 1 on)
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: an int for ODE mode on/off
//==================================================================================================
// command: ASP_CMD_SET_ODE_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Set ODE mode
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - ODE mode on, 0 - ODE mode off
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_SET_DSP_OVERWRITE_MIC0
//--------------------------------------------------------------------------------------------------
// description:
//  Enable DSP debug mode which overwrite mic0 samples with increasing sequence
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - debug mode on, 0 - debug mode off
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_ASP_DEBUG_INFO
//--------------------------------------------------------------------------------------------------
// description:
//  Get ASP debug info in json string format
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: ASP debug info
//==================================================================================================
// command: ASP_CMD_SET_ASP_INPUT_INJECTION
//--------------------------------------------------------------------------------------------------
// description:
//  Start/stop ASP input injection. (Support any active ASP pipeline.)
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 2 * sizeof(int) or 3 * sizeof(int)
//  data: int[0] - pipeline id
//        int[1] - enable/disable
//        int[2] - file descriptor for input signal (optional, needed when enable injection)
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_DIAMOND_CTRL
//--------------------------------------------------------------------------------------------------
// description:
//  Query the status of the DSP DIAMOND proxy and - if on - force it to resend the JSON manifest
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 0
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: 1 - DIAMOND proxy is on, 0 - DIAMOND proxy is off
//==================================================================================================
// command: ASP_CMD_SET_DAC_GAIN
//--------------------------------------------------------------------------------------------------
// description:
//  Pass DAC gains JSON string sent by audio HAL to DspHandler, next DspHandler reads calibration
//  data from file system and updates DSP FW with data read and DAC gains
//--------------------------------------------------------------------------------------------------
// command format:
//  size: varies
//  data: char*
//==================================================================================================
// command: ASP_CMD_GET_DIAMOND_ENDPOINT_CTRL
//--------------------------------------------------------------------------------------------------
// description:
//  Get the value of a DSP DIAMOND property according to endpoint's and property's ids
//--------------------------------------------------------------------------------------------------
// command format:
//  size: 2 * sizeof(int)
//  data: int[0] - DIAMOND endpoint's unique_id to control
//        int[1] - ID of the property to be set
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(tu_diamond_ep_prop_value)
//  data: property's value
//==================================================================================================
// command: ASP_CMD_SET_MUSIC_VISUALIZER
//--------------------------------------------------------------------------------------------------
// description:
//  Pass the music visualizer parameter values to AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(music_visualizer_config_t)
//  data: music visualizer parameter data
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: return code
//==================================================================================================
// command: ASP_CMD_GET_MUSIC_VISUALIZER
//--------------------------------------------------------------------------------------------------
// description:
//  Get the music visualizer feature data from AFE
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: number of requested music visualizer features
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(music_visualizer_features_t)
//  data: music visualizer feature datas, return code and return size
//==================================================================================================
// command: ASP_CMD_SET_MUSIC_VISUALIZER_ENABLE
//--------------------------------------------------------------------------------------------------
// description:
//  Enable/Disable music visualizer to get the music feature data
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(bool)
//  data: true - enable, false - disable
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: sizeof(int)
//  data: return code
//==================================================================================================
// command: ASP_CMD_SET_PLAYBACK_MUTE_STATE
//--------------------------------------------------------------------------------------------------
// description:
//  Set internal speaker playback to mute
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: 1 - Mute playback, 0 - Unmute playback
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//  data: N/A
//==================================================================================================
// command: ASP_CMD_GET_DSP_AUDIO_FORMAT
//--------------------------------------------------------------------------------------------------
// description:
//  Get audio format for a specific DSP pipeline
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: DSP channel id
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: varies
//  data: JSON string for audio format of a specific DSP pipeline
//==================================================================================================
// command: ASP_CMD_SET_WWF_MODE
//--------------------------------------------------------------------------------------------------
// description:
//  Set wakeword free mode for UED feature
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: WWF mode
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//==================================================================================================
// command: ASP_CMD_SET_EFUM
//--------------------------------------------------------------------------------------------------
// description:
//  Set EFUM (Enhanced Follow Up Mode) setting UED feature
//--------------------------------------------------------------------------------------------------
// command format:
//  size: sizeof(int)
//  data: EFUM
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//==================================================================================================
// command: ASP_CMD_SET_UED
//--------------------------------------------------------------------------------------------------
// description:
//  Set Command to control UED (User Engagment Detection) feature
//--------------------------------------------------------------------------------------------------
// command format:
//  size: Depends on the input string
//  data: Json string of the type {"uedCmdId": <int>, "uedCmdValue": <float>}
//--------------------------------------------------------------------------------------------------
// reply format:
//  size: 0
//==================================================================================================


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
} aas_output_flags_t;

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
} aas_track_usage_t;

typedef enum {
  // keep in sync with system/media/audio/include/system/audio-base.h
  ASP_TRACK_CONTENT_TYPE_UNKNOWN = 0u,
  ASP_TRACK_CONTENT_TYPE_SPEECH = 1u,
  ASP_TRACK_CONTENT_TYPE_MUSIC = 2u,
  ASP_TRACK_CONTENT_TYPE_MOVIE = 3u,
  ASP_TRACK_CONTENT_TYPE_SONIFICATION = 4u,
} aas_track_content_type_t;

typedef struct aas_track_metadata {
  aas_track_usage_t         usage;
  aas_track_content_type_t  content_type;
  float                     gain;
} aas_track_metadata_t;

typedef struct aas_source_metadata {
  int                   track_count; //number of tracks in this pipeline
  aas_output_flags_t    stream_flags; //any flag applied on this pipeline.
  aas_track_metadata_t* track_metadata; //metadata array
} aas_source_metadata_t;

#endif // ASPUTILSS_H
