/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifndef AUDIOALGOCLIENT_H
#define AUDIOALGOCLIENT_H

#include <aidl/amazon/hardware/aas/BnAudioAlgoService.h>
#include "DummyClient.h"
#include "AspUtils.h"

using namespace ::aidl::amazon::hardware::aas;

class AudioAlgoClient {
public:
    AudioAlgoClient();
    ~AudioAlgoClient();

    /**
    * Connect to aas service
    *
    * @return ture on success
    */
    bool aas_connect();

    /**
    * Create audio algorithm module
    *
    * @param  type      Module type
    * @return int64_t      Module handler
    */
    int64_t aas_create_module(AudioAlgoModuleType type);

    /**
    * Destroy audio algorithm module
    * @param  moduleHandler     Module handler
    * @return boolean		    true on success
    */
    bool aas_destroy_module(int64_t moduleHandler);

    /**
    * Set audio event callback listener
    *
    * @param  in_cbk
    * @return 0 on success.
    */
    int aas_register_listener(const std::shared_ptr<IAspEventCallback>& in_cbk);

    /**
    * Unregister audio listener
    *
    * @param  in_cbk
    * @return 0 on success.
    */
    int aas_unregister_listener(const std::shared_ptr<IAspEventCallback>& in_cbk);

    /**
    * Send a command and receive a response
    * @param  pipelineHandler   Pipeline handler. 0 for global commands.
    * @param  cmd_code   		Command code
    * @param  cmd_data   		Command data
    * @param  reply_data 		Reply data
    * @return 0 on success.
    *        -EINVAL if pipeline is invalid or command is not supported
    */
    int aas_command(
        int64_t pipelineHandler,
        int cmd_code, size_t cmd_size, const void* cmd_data,
        size_t* reply_size, void* reply_data);

    /**
    * Start capturing PCM data.
    * @param Pipeline   Pipeline. See {@link asp_pipeline_type_t}
    * @param fdIn       File descriptor for writing input data
    * @param fdOut      File descriptor for writing input data
    * @param fdRef      File descriptor for writing input data
    * @param fdAecOut   File descriptor for writing input data
    * @return 0 on success
    */
    int startCapture(AspPipelineType type,
        int fdIn,
        int fdOut,
        int fdRef,
        int fdAecOut);

    /**
    * Stop capturing PCM data.
    * @param pipelineHandler   Pipeline. See {@link asp_pipeline_type_t}
    * @return 0 on success
    */
    int  stopCapture(AspPipelineType type);

    /**
    * Start injecting PCM data.
    * @param Pipeline    Pipeline. See {@link asp_pipeline_type_t}
    * @param bypass      Bypass mode. See {@link asp_bypass_type_t}
    * @param fdIn        File descriptor for reading input data
    * @param fdOut       File descriptor for reading output data
    * @param fdRef       File descriptor for reading reference data
    * @param fdAecOut    File descriptor for reading aec output data
    * @return android::OK on success
    */
    int startInjection(AspPipelineType type,
        int32_t bypass,
        int fdIn,
        int fdOut,
        int fdRef,
        int fdAecOut);

    /**
    * Stop injecting PCM data.
    * @param pipeline   Pipeline. See {@link asp_pipeline_type_t}
    * @return android::OK on success
    */
    int stopInjection(AspPipelineType type);

    /**
    * Set the external reference sync status.
    *
    * @param  pipelineHandler   Pipeline handler.
    * @param  sync_status       The reference sync status .
    * @return 0 on success
    */
    int aas_set_ext_ref_sync_status(int64_t pipelineHandler, AspRefSyncStatus sync_status);

    /**
    * Set device.
    * Pipleine may run different algorithms (or use different parameters)
    * depending on a device connected.
    * Default device is ASP_DEVICE_NONE.
    *
    * @param  pipelineHandler   Pipeline handler.
    * @param  devices           Devices the pipeline connected to.
                        Combination of ASP_DEVICE_ constants.
    * @return 0 on success.
    *        -EINVAL if pipeline or device is invalid
    */
    int aas_set_device(int64_t pipelineHandler, uint32_t devices);

    /**
    * Create audio signal processing pipeline
    *
    * @param  type              Pipeline type.
    * @param  in_format         Input audio format.
    * @param  in_channels       Number of input channels
    * @param  in_sample_rate    Input sample rate (samples per second)
    * @param  out_format        Output audio format.
    * @param  out_channels      Number of output channels
    * @param  out_sample_rate   Output sample rate (samples per second)
    * @return int64_t           Pipeline handler
    */
    int64_t aas_create_pipeline(AspPipelineType type,
        uint32_t in_format, unsigned int in_channels, unsigned int in_sample_rate,
        uint32_t out_format, unsigned int out_channels, unsigned int out_sample_rate);

    /**
    * Destroy audio signal processing pipeline
    *
    * @param  pipelineHandler   Pipeline handler.
    * @return 0 on success.
    *         -EINVAL if pipeline is invalid.
    */
    int aas_destroy_pipeline(int64_t pipelineHandler);

        /**
    * Process audio samples.
    *
    * @param  pipelineHandler Pipeline handler.
    * @param  in_buf          Input samples buffer.
    *                         Buffer size is <input sample size> * <number of channels> * in_sample_count.
    *                         Samples are interleaved i.e. <ch0.sm0><ch1.sm0><ch0.sm1><ch1.sm1> etc.
    * @param  in_sample_count Input sample count. Output: how many samples processed.
    *                         This need to be integral multiple of asp_init_info_t::playbackFrameLength
    *                         if the parameter is supplied within asp_init.
    * @param  out_buf         Output samples buffer, NULL for {@link ASP_PIPELINE_TYPE_A2DP} as it
                              does not perform actual processing.
    *                         Buffer size is <output sample size> * <number of channels> * out_sample_count.
    *                         Samples are interleaved i.e. <ch0.sm0><ch1.sm0><ch0.sm1><ch1.sm1> etc.
    * @param  out_sample_count Output sample count. Output: how many samples produced.
    * @param  delay_ns        Delay on capture or playback path for the samples.
    * @param  time_stamp      Timestamp associated with {@link delay_ns}
    * @return 0 on success.
    *        -EINVAL if pipeline or other parameter is invalid.
    *        -ENODATA processing is finished, pipeline is disabled etc.
    */
    int aas_process(int64_t pipelineHandler, const void* in_buf, uint32_t in_bytes, size_t* in_sample_count,
        void* out_buf, uint32_t* out_bytes, size_t* out_sample_count, int delay_ns, struct timespec time_stamp);

    /**
    * get Dummy module
    * @param  moduleHandler      Module handler
    * @return IDummy    instance
    */
    std::shared_ptr<DummyClient> aas_getDummy(int64_t moduleHandler);

private:
    std::shared_ptr<IAudioAlgoService> aasService;

};

#endif // AUDIOALGOCLIENT_H
