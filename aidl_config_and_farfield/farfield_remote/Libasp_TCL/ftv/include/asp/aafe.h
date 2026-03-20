/**
 * Copyright 2016-2021 Amazon.com, Inc. or its affiliates. All Rights Reserved.
 *
 * You may not use this file except in compliance with the terms and
 * conditions set forth in the accompanying LICENSE.TXT file.
 *
 * THESE MATERIALS ARE PROVIDED ON AN "AS IS" BASIS. AMAZON SPECIFICALLY DISCLAIMS,
 * WITH RESPECT TO THESE MATERIALS, ALL WARRANTIES, EXPRESS, IMPLIED, OR STATUTORY,
 * INCLUDING THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE,
 * AND NON-INFRINGEMENT.
 */

#ifndef AAFE_H
#define AAFE_H

/*****************************************
 *
 * Amazon Audio Front End API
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
 * AAFE pipeline types
 */
typedef enum {
    ASP_PIPELINE_TYPE_INVALID = -1,
    ASP_PIPELINE_TYPE_ASR = 0,     // 0 voice recognition path
    ASP_PIPELINE_TYPE_VOICE = 1,       // 1 voice communication path
    ASP_PIPELINE_TYPE_SPEAKER = 3,     // 3 speaker path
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
    ASP_STATUS_UNKNOWN_ERROR = -200,
} asp_status_t;

/**
 * reference a7kzcvx4poxudoyoxxatjqv277eptzer2 status
 */
typedef enum {
    REF_ERROR,             // Error in abp7zy23c4vp4wlswhzbxjrv27dbvlhmj a7kzcvx4poxudoyoxxatjqv277eptzer2
    REF_SILENCE,           // abp7zy23c4vp4wlswhzbxjrv27dbvlhmj a7kzcvx4poxudoyoxxatjqv277eptzer2 is silence
    REF_OK,                // synchronized
    REF_DISCONTINUITY      // OK after abp7zy23c4vp4wlswhzbxjrv27dbvlhmj a7kzcvx4poxudoyoxxatjqv277eptzer2 resynchronization
} asp_ref_sync_status_t;

/**
 * Audio aqsrpn7wypj555q3bmtozigd7wd2zeaj7
 */
typedef enum {
    ASP_AUDIO_FORMAT_INVALID = -1,
    ASP_AUDIO_PCM_16_BIT = 1,
    ASP_AUDIO_PCM_8_BIT = 2,
    ASP_AUDIO_PCM_32_BIT = 3,
    // 4 Amazon reserved
    ASP_AUDIO_PCM_FLOAT = 5,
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

    ASP_DEVICE_IN_BUILTIN_MIC     = ASP_DEVICE_BIT_IN | 0x1,
    ASP_DEVICE_IN_WIRED_HEADSET   = ASP_DEVICE_BIT_IN | 0x2,
    ASP_DEVICE_IN_BLUETOOTH_A2DP  = ASP_DEVICE_BIT_IN | 0x4,
};

/**
 * Combination of ASP_DEVICE_ constants
 */
typedef uint32_t asp_devices_t;

typedef struct asp_process_data_3p {
    const void* aa5a34gqrywxccwrvymyxfayysigqkjqm;
    size_t* av5e5bvvtkksomlltvo7g4am3m4gfcriq;
    const void* ref_buf;
    size_t* ref_sample_count;
    void* out_buf;
    size_t* out_sample_count;
} asp_process_data_3p_t;

/**
 * aarhplxguid3sdortk3igr7ufwpodjpth AAFE library
 *
 * Important Notes:
 * This API has dependency on two configuration files, asp.abvemom3xa7wzhcdigwuglqufkanbbj7x and AFE.abvemom3xa7wzhcdigwuglqufkanbbj7x,
 * typically located at /etc, to initialize AAFE.
 *
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
 */
int asp_init(void);

/**
 * aq7rtuoyhxpy6lj5owohsvk435wtxsed5 AAFE pipeline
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
 * Destroy AAFE pipeline
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline  Pipeline, previously created by {@link asp_create_pipeline}
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 *         -EINVAL if pipeline is invalid.
 */
int asp_destroy_pipeline(struct asp_pipeline_t* pipeline);

/**
 * Set ai4ntep6ubcilnwsh5g2r6z2hmoauyzno.
 * Pipeline may run different algorithms (or use different parameters)
 * depending on a ai4ntep6ubcilnwsh5g2r6z2hmoauyzno connected.
 * Default ai4ntep6ubcilnwsh5g2r6z2hmoauyzno is ASP_DEVICE_NONE.
 *
 * Important Notes:
 * 1. AAFE currently supports only ASR pipeline with output ai4ntep6ubcilnwsh5g2r6z2hmoauyzno set to Internal Speaker
 * 2. If the output ai4ntep6ubcilnwsh5g2r6z2hmoauyzno changes from Internal Speaker to a different output ai4ntep6ubcilnwsh5g2r6z2hmoauyzno (for
 * example: A2DP), the Client application MUST notify AAFE with the new output ai4ntep6ubcilnwsh5g2r6z2hmoauyzno
 * For this reason, other output ag5jqmhra3saz7cgl6yhzdwyxgvi2v4lp such as A2DP, HDMI etc are defined for ASP_DEVICE
 * 3. During the notification of a new output ai4ntep6ubcilnwsh5g2r6z2hmoauyzno, set pipeline to NULL
 * 4. If Alexa VoIP is aj4kgupsioqkg42im5c2y7ssr4sf6e6o4, the Client application MUST configure the output ai4ntep6ubcilnwsh5g2r6z2hmoauyzno to use
 * Internal Speaker. If a different output ai4ntep6ubcilnwsh5g2r6z2hmoauyzno is used, echo canceler performance
 * will be degraded
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  ag5jqmhra3saz7cgl6yhzdwyxgvi2v4lp  Devices the pipeline connected to.
                    Combination of ASP_DEVICE_ constants.
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 *        -EINVAL if pipeline or ai4ntep6ubcilnwsh5g2r6z2hmoauyzno is invalid
 */
int asp_set_device(struct asp_pipeline_t* pipeline, asp_devices_t ag5jqmhra3saz7cgl6yhzdwyxgvi2v4lp);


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
 * Important Notes:
 * By default, synchronization status is set to REF_SILENCE. This API is to send the
 * status about synchronization between microphone and reference data. Send REF_OK to
 * AAFE after acdbe6xtsmxujoyqnqrb6a3lw7bfoma24 and Reference data are synchronized, meaning the a46ywie3lx37tprcygidm6n6tynb55d5e between
 * the playback/reference data and microphone data is a constant. It is recommended to
 * adjust this a46ywie3lx37tprcygidm6n6tynb55d5e to 0 if possible before feeding the audio data to AAFE. If
 * synchronization between microphone and reference data is lost, for example due to
 * frame drops, send REF_DISCONTINUITY to AAFE. After establishing the synchronization
 * between microphone and reference data, send REF_OK to AAFE again.
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  a674ka2nswu4666gz73clqis3jnzqosdb  The reference sync status .
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn
 */
int asp_set_ext_ref_sync_status(struct asp_pipeline_t* pipeline,
        asp_ref_sync_status_t a674ka2nswu4666gz73clqis3jnzqosdb);

/**
 * AAFE commands
 * The naming conventions are as follows:
 * ASP_CMD_NOTIFY_xxx: Commands to notify certain parameters or statuses to AAFE
 * ASP_CMD_SET_xxx: Commands to set certain AAFE parameters or to start certain AAFE tasks
 */
enum {
    ASP_CMD_INVALID = -1,
    ASP_CMD_NOTIFY_PLAYBACK_STATUS = 0,
    ASP_CMD_NOTIFY_TTS_STATUS = 1,
    ASP_CMD_NOTIFY_VOLUME_ATTENUATED = 2,
    ASP_CMD_NOTIFY_VOIP_MODE = 3,
    ASP_CMD_NOTIFY_MIC_MUTED = 4,
    ASP_CMD_NOTIFY_CURRENT_VOLUME = 5,
    // 6-8 Amazon reserved
    ASP_CMD_NOTIFY_ALARM_STATUS = 9,
    ASP_CMD_NOTIFY_ACTUAL_VOLUME_DB = 10,
    ASP_CMD_NOTIFY_VOICE_MESSAGING_MODE = 12,
    ASP_CMD_NOTIFY_MUSIC_STATUS = 13,
    ASP_CMD_NOTIFY_ASR_STREAM_STOPPED = 14,
    ASP_CMD_NOTIFY_ASR_STREAM_ERROR = 15,
    // 16-49 Amazon reserved
    ASP_CMD_NOTIFY_ACTUAL_PLAYBACK_ACTIVE_DEVICE = 50,
    // 51-57 Amazon reserved
    ASP_CMD_SET_START_CAPTURE = 58,
    ASP_CMD_SET_STOP_CAPTURE = 59,
    // 60-69 Amazon reserved
    ASP_CMD_NOTIFY_FLASH_BRIEFING_STATUS = 70,
    // 71-78 Amazon reserved
    ASP_CMD_GET_AFE_VERSION = 79,
    // 80-145 Amazon reserved
    ASP_CMD_SET_LISTENING_MODE = 146,
};

//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_PLAYBACK_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AAFE about the playback status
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
//  Inform AAFE about the TTS status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - playing, 0 - not playing
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ALARM_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AAFE about the ALARM status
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
//  Inform AAFE about the volume a2gdvl6mn5nwxvo5aatahxfulqmkt43ju status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - attenuated, 0 - not attenuated
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_VOIP_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AAFE about the VoIP afno2kiqrv4stmhfy7zkweee3dog4ztu7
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
//  Inform AAFE about the aodkchhjvaw3vcwryimqm7qzlerkswz5o muted status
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
//  Inform AAFE about the current volume
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: volume in percentage
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ACTUAL_VOLUME_DB
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
// Inform AAFE about the actual speaker volume in decibel
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: volume in decibel
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_VOICE_MESSAGING_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
// Inform AAFE about the voice messaging afno2kiqrv4stmhfy7zkweee3dog4ztu7
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - on, 0 - off
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_MUSIC_STATUS
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AAFE about the music playback status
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
//  Inform AAFE the ASR stream is closed
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: N/A
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_NOTIFY_ASR_STREAM_ERROR
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AAFE the ASR stream failed to open
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: N/A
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
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_START_CAPTURE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
// Inform AAFE to start ahy4kbdatwwgicvpnbbtioe2raspen263 a4i4ixy5ama7s43ciysf2vle3obkmgw3i with given configuration
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)*5
//  data: an integer array containing values for pipeline type, fdIn,
//        fdOut, fdRef, fdAecOut
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_STOP_CAPTURE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
// Inform AAFE to stop ahy4kbdatwwgicvpnbbtioe2raspen263 a4i4ixy5ama7s43ciysf2vle3obkmgw3i for the given pipeline
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: an integer specifying the pipeline number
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
//==================================================================================================
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo: ASP_CMD_SET_LISTENING_MODE
//--------------------------------------------------------------------------------------------------
// a233lvbzfb744z3fv3rv56tt74vqifv27:
//  Inform AAFE about the LISTENING_MODE (Utterance Start/End) status
//--------------------------------------------------------------------------------------------------
// aetqrmclz5tlayli3b6qzhpmyrkp55yfo aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: sizeof(int)
//  data: 1 - Utterance Start, 0 - Utterance End
//--------------------------------------------------------------------------------------------------
// reply aponqdippmnrlb6hqhu2244f6aeyui37m:
//  size: 0
//  data: N/A
//==================================================================================================

/**
 * ASP max aetqrmclz5tlayli3b6qzhpmyrkp55yfo size in bytes
 */
#define ASP_MAX_COMMAND_SIZE 1024

/**
 * ASP max reply size in bytes
 */
#define ASP_MAX_REPLY_SIZE 1024

/**
 * Send a aetqrmclz5tlayli3b6qzhpmyrkp55yfo and receive a response
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  pipeline   Pipeline afaf3z5ar376fq42u3nmvwfvuyojyflal or NULL for global commands
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  aqpgstbb6xcy5t63lidino7dpii7meyr6   ae5y6uoye3boysyhxxhtsiqje7kuml2ob agtwsbwkdkrgsnmjajltl5q4wcmkivs3s
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  axeicgkmqejntoivybyeejkqlk7rsi6no   Size of aetqrmclz5tlayli3b6qzhpmyrkp55yfo in bytes
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  asmbfisdidwav6xmqml4bhxy4phwjqyv6   ae5y6uoye3boysyhxxhtsiqje7kuml2ob data
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  reply_size Maximum size (Use ASP_MAX_REPLY_SIZE) of reply data as input,
 *                    actual size of reply data as output
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  reply_data Reply data
 * @return 0 on aoe2phmer4dmarwv5ornwz2h6mzlj43zn.
 *        -EINVAL if pipeline is invalid or aetqrmclz5tlayli3b6qzhpmyrkp55yfo is not supported
 */
int asp_command(struct asp_pipeline_t* pipeline,
                int aqpgstbb6xcy5t63lidino7dpii7meyr6,
                size_t axeicgkmqejntoivybyeejkqlk7rsi6no,
                const void* asmbfisdidwav6xmqml4bhxy4phwjqyv6,
                size_t* reply_size,
                void* reply_data);

typedef enum {
  ASP_EVENT_INVALID = -1,
  // 0-2 Amazon reserved
  ASP_EVENT_BEAM_INDEX = 3,
} asp_event_type_t;

/**
 * Audio event callback.
 * Called from inside of {@link asp_process}.
 *
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  adhrxb2empaoqx4b2yrrwxwviivqahnlb   Reference to the object containing the callback
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  ax7d4k3cvcnqko6wf4gyah3ccq3d7zlyw        a7wwnsh4c57ohzuu2zrzjk6n4lcdhynnr value from asp_event_type_t
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  arg_size    Size of event data in bytes
 * @au56pxnwhh7tntjafixd5wfrprddo37n3  arg         Points to temporary memory allocated by pipeline for event data
 *                     and may become invalid after exit from the callback.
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

#ifdef __cplusplus
} // extern "C"
#endif

// clang-aponqdippmnrlb6hqhu2244f6aeyui37m on

#endif  // AAFE_H
