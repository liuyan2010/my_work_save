/*
 * Copyright (C) 2011 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
/*
 * Portions of this file are copyright 2018 - 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PORTIONS OF THIS FILE ARE AMAZON PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 *
 * Amazon modifications are indicated by [Metatag(*) comments].
 */

#define LOG_TAG "audio_remote_hal"
//#define LOG_NDEBUG 0
#include <pthread.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <log/log.h>
#include <cutils/sockets.h>
#include <cutils/properties.h>

#include <utils/String8.h>

#include <hardware/hardware.h>
#include <system/audio.h>
#include <hardware/audio.h>
#include <hardware_legacy/AudioSystemLegacy.h>

#include "opus_codec/opus_codec.h"
#ifdef FOS_LE_VOICE_DATA_QUALIFIER_BLUETOOTH_DEF
#include "voice_data_qualifier.h"
#endif

#include <cstdlib>
#include <cstring>
#include <memory>
#include <stdio.h>
#include <unistd.h>
#include <utils/String8.h>
#include <vector>

#include "amazon_log.h"
#include "remote_audio_codec.h"
#include "single_audio_decoder.h"
#include "opus_codec/opus_codec.h"
#include "adpcm_codec/imaadpcm_codec.h"
#include "ftv_odm_remote_audio.h"

int circ_buffer_start = 0;
int circ_buffer_end = 0;
static int buff_size;
static int frame_size;
static int decoded_size;
static int decoded_pcm_count;
static int sample_rate;
static int channel_num;
static audio_channel_mask_t channel_mask;
static audio_format_t audio_format;
static char * parameters;
static int input_frames_lost;
static RemoteAudioCodecType CODEC_TYPE = CODECTYPE_UNKNOWN;
SingleAudioDecoder& decoderInstance = SingleAudioDecoder::getInstance();

std::vector<unsigned char> circ_buffer;

android::String8 mSearchSourceVid;
android::String8 mSearchSourcePid;
android::String8 mSearchSourceSerial;

int bt_socket = -1;

#define BLEREMOTE_AUDIO_MAGIC       'B'
#define BLEREMOTE_AUDIO_GET_PARAM   _IOR(BLEREMOTE_AUDIO_MAGIC, 1, unsigned int)
#define BLEREMOTE_AUDIO_SEARCH_ENDED   _IOR(BLEREMOTE_AUDIO_MAGIC, 2, unsigned int)
#define REMOTE_AUDIO_ENABLE_PROP "ro.odm.remote_audio.enable"
#define REMOTE_AUDIO_DUMP_ENABLE_PROP "vendor.hal.remote_audio.dump.hal"
#define UPDATE_PARAMETER_OK 0

static int dumpFD = -1;
static int pcmFD = -1;

#define MAX(x, y) (((x) > (y)) ? (x) : (y))
#define MIN(x, y) (((x) < (y)) ? (x) : (y))

using namespace android;

#ifdef FOS_LE_VOICE_DATA_QUALIFIER_BLUETOOTH_DEF
static VoiceDataQualifier * voice_qualifier = nullptr;
#endif

/* Metrics variables */
static uint32_t decoded_total_bytes = 0;
static int raw_read_errors = 0;
static int decode_errors = 0;
static int buff_underflow_errors = 0;
static int buff_overflow_errors= 0;

static audio_stream_in_odm_t *odm_audio;
static bool is_odm_codec_enabled = false;
static bool is_audio_dump_enable = false;

struct stub_audio_device {
    struct audio_hw_device device;
};

struct stub_audio_device *adev = NULL;

struct stub_stream_out {
    struct audio_stream_out stream;
};

RemoteAudioCodecType getCodecType(int bt_socket) {
    IOCTLCodecType socketCodec;
    RemoteAudioCodecType codecType;
    int result = ioctl(bt_socket, BLEREMOTE_AUDIO_GET_PARAM, &socketCodec);
    if (result < 0) {
        ALOGE("BT Socket Get IOCTL Failed with Result: %d, Error: %s", result, strerror(errno));
        codecType = CODECTYPE_ERROR;
        return codecType;
    }
    if (socketCodec == IOCTL_OPUS) {
        ALOGV("Current codec is OPUS");
        codecType = OPUS;
    } else if (socketCodec == IOCTL_ADPCM) {
        ALOGV("Current codec is ADPCM");
        codecType = IMAADPCM;
    } else if (socketCodec == IOCTL_ODM){
        ALOGV("Current codec is ODM");
        codecType = ODM;
    } else {
        ALOGV("Unknown codec type");
        codecType = CODECTYPE_UNKNOWN;
    }
    return codecType;
}

int updateCodecParameters(RemoteAudioCodecType type) {
    switch (type) {
        case OPUS:
           CODEC_TYPE = OPUS;
           buff_size = 1600;
           frame_size = 80;
           decoded_size = 640;
           decoded_pcm_count = 320;
           sample_rate = 16000;
           channel_num = 1;
           channel_mask = AUDIO_CHANNEL_IN_MONO;
           audio_format = AUDIO_FORMAT_PCM_16_BIT;
           parameters = const_cast<char*>("");
           input_frames_lost = 0;
           break;
        case IMAADPCM:
           CODEC_TYPE = IMAADPCM;
           buff_size = 3200;
           frame_size = 160;
           decoded_size = 640;
           decoded_pcm_count = 320;
           sample_rate = 16000;
           channel_num = 1;
           channel_mask = AUDIO_CHANNEL_IN_MONO;
           audio_format = AUDIO_FORMAT_PCM_16_BIT;
           parameters = const_cast<char*>("");
           input_frames_lost = 0;
           break;
        default:
           ALOGE("Unknown codec type");
           return -EINVAL;
   }
    int ret = UPDATE_PARAMETER_OK;
    circ_buffer.clear();
    circ_buffer.resize(buff_size);
    circ_buffer_start = 0;
    circ_buffer_end = 0;
    decoderInstance.initDecoder(type, channel_num, buff_size, frame_size,
            decoded_size, sample_rate);
    if (!decoderInstance.getDecoder())
    {
        ALOGE("Error initializing decoder");
        ret = -EINVAL;
    } else {
        ret = UPDATE_PARAMETER_OK;
    }
   return ret;
}

static uint32_t out_get_sample_rate(const struct audio_stream *stream)
{
    return 44100;
}

static int out_set_sample_rate(struct audio_stream *stream, uint32_t rate)
{
    return 0;
}

static size_t out_get_buffer_size(const struct audio_stream *stream)
{
    return 4096;
}

static audio_channel_mask_t out_get_channels(const struct audio_stream *stream)
{
    return AUDIO_CHANNEL_OUT_STEREO;
}

static audio_format_t out_get_format(const struct audio_stream *stream)
{
    return AUDIO_FORMAT_PCM_16_BIT;
}

static int out_set_format(struct audio_stream *stream, audio_format_t format)
{
    return 0;
}

static int out_standby(struct audio_stream *stream)
{
    return 0;
}

static int out_dump(const struct audio_stream *stream, int fd)
{
    return 0;
}

static int out_set_parameters(struct audio_stream *stream, const char *kvpairs)
{
    return 0;
}

static char * out_get_parameters(const struct audio_stream *stream, const char *keys)
{
    return strdup("");
}

static uint32_t out_get_latency(const struct audio_stream_out *stream)
{
    return 0;
}

static int out_set_volume(struct audio_stream_out *stream, float left,
                          float right)
{
    return 0;
}

static ssize_t out_write(struct audio_stream_out *stream, const void* buffer,
                         size_t bytes)
{
    /* XXX: fake timing for audio output */
    usleep(bytes * 1000000 / audio_stream_out_frame_size(stream) /
           out_get_sample_rate(&stream->common));
    return bytes;
}

static int out_get_render_position(const struct audio_stream_out *stream,
                                   uint32_t *dsp_frames)
{
    return -EINVAL;
}

static int out_add_audio_effect(const struct audio_stream *stream, effect_handle_t effect)
{
    return 0;
}

static int out_remove_audio_effect(const struct audio_stream *stream, effect_handle_t effect)
{
    return 0;
}

static int out_get_next_write_timestamp(const struct audio_stream_out *stream,
                                        int64_t *timestamp)
{
    return -EINVAL;
}

static uint32_t in_get_sample_rate(const struct audio_stream *stream)
{
    return sample_rate;
}

static int in_set_sample_rate(struct audio_stream *stream, uint32_t rate)
{
    return 0;
}

static size_t in_get_buffer_size(const struct audio_stream *stream)
{
    return buff_size;
}

static audio_channel_mask_t in_get_channels(const struct audio_stream *stream)
{
    return channel_mask;
}

static audio_format_t in_get_format(const struct audio_stream *stream)
{
    return audio_format;
}

static int in_set_format(struct audio_stream *stream, audio_format_t format)
{
    return 0;
}

static int in_standby(struct audio_stream *stream)
{
    return 0;
}

static int in_dump(const struct audio_stream *stream, int fd)
{
    return 0;
}

static int in_set_parameters(struct audio_stream *stream, const char *kvpairs)
{
    return 0;
}

static char * in_get_parameters(const struct audio_stream *stream,
                                const char *keys)
{
    return parameters;
}

static int in_set_gain(struct audio_stream_in *stream, float gain)
{
    return 0;
}

static ssize_t in_read(struct audio_stream_in *stream, void* buffer,
                       size_t bytes)
{
    ssize_t bytes_read = 0;
    unsigned int chunk_size = 0;
    if (circ_buffer_end >= circ_buffer_start)
        chunk_size = circ_buffer_end - circ_buffer_start;
    else
        chunk_size = (buff_size - circ_buffer_start) + circ_buffer_end;
    if (chunk_size < bytes/decoded_size*frame_size)
    {
        // Remain 1 byte empty to avoid  circ_buffer_end slip to circ_buffer_start.
        // circ_buffer_end equals circ_buffer_start will be treated as empty ring buffer,
        unsigned int bytes_to_read = (buff_size-chunk_size-1)/frame_size*frame_size;
        int repeat = 0;
        bytes_to_read = MAX(bytes_to_read, frame_size);
        if (bytes_to_read > bytes)
            bytes_to_read = bytes;

        ALOGD("Begin read from bt socket, bytes_to_read %d", bytes_to_read);
        for (repeat = 0; repeat < 30; repeat++)
        {
            bytes_read = read(bt_socket, (char*)buffer, bytes_to_read);
            if (bytes_read == -1)
            {
                raw_read_errors++;
                ALOGE("Error reading from bt socket. errno = %d raw_read_errors %d",
                      errno, raw_read_errors);
                return 0;
            }
            if (bytes_read != 0) break;
            // To unblock audio flinger, it should give data every 20ms (360 / 16000).
            // If no data is provided, audio flinger itself calls this function every 5ms
            // (kRecordThreadSleepUs). If the value in audioflinger is modified, it's best
            // to change this value together. But this value * repeat must > 20ms.
            usleep(5000);
        }
        ALOGV("circ_buffer_start %d circ_buffer_end %d -> "
              "bytes %zu chunk_size %d bytes_to_read %zd repeat %d bytes_read %zd",
              circ_buffer_start, circ_buffer_end,
              bytes, chunk_size, bytes_to_read, repeat, bytes_read);
    }
    if (bytes_read != 0)
    {
        if (bytes_read > buff_size - circ_buffer_end)
        {
            ssize_t first_chunk_size = buff_size - circ_buffer_end;
            ssize_t second_chunk_size = bytes_read - first_chunk_size;

            // circ_buffer_end slip to circ_buffer_start is disallowed here,
            // as no flag is defined to distiguish if buffer is empty or full.
            if (circ_buffer_end < circ_buffer_start || second_chunk_size >= circ_buffer_start)
            {
                buff_overflow_errors++;
                ALOGE("BUFFER OVERFLOW - buff_overflow_errors=%d", buff_overflow_errors);
                return 0;
            }
            memcpy(circ_buffer.data() + circ_buffer_end, buffer, first_chunk_size);
            memcpy(circ_buffer.data(), static_cast<char*>(buffer) + first_chunk_size,
                    second_chunk_size);
            circ_buffer_end = second_chunk_size;
            ALOGV("Wrote two chunks, end is now at %d", circ_buffer_end);
        }
        else
        {
            // circ_buffer_end slip to circ_buffer_start is disallowed here,
            // as no flag is defined to distiguish if buffer is empty or full.
            if (circ_buffer_end < circ_buffer_start
                    && circ_buffer_end + bytes_read >=  circ_buffer_start)
            {
                buff_underflow_errors++;
                ALOGE("BUFFER OVERFLOW - buff_underflow_errors=%d", buff_underflow_errors);
                return 0;
            }
            memcpy(circ_buffer.data() + circ_buffer_end, buffer, bytes_read);
            ALOGV("circ_buffer_end was %d, now %zd", circ_buffer_end, circ_buffer_end + bytes_read);
            circ_buffer_end += bytes_read;
        }
    }

    //get size of chunk
    if (circ_buffer_end >= circ_buffer_start)
        chunk_size = circ_buffer_end - circ_buffer_start;
    else
        chunk_size = (buff_size - circ_buffer_start) + circ_buffer_end;

    // Reset read bytes size to record total PCM bytes size
    bytes_read = 0;
    //send to decoder in blocks of full frame (80)
    ALOGD("Begin decode : ");
    while (chunk_size >= frame_size && ((size_t)(bytes_read + decoded_size) <= bytes))
    {
        std::vector<int16_t> decoded_buf(decoded_pcm_count);
        std::vector<unsigned char> encoded_buf(frame_size);
        if (circ_buffer_end > circ_buffer_start)
            memcpy(encoded_buf.data(), circ_buffer.data() + circ_buffer_start, frame_size);
        else
        {
            ALOGV("Split copy to encoded buf");
            int first_chunk_size = MIN(frame_size, buff_size - circ_buffer_start);
            ALOGV("First chunk size: %d starting at %d", first_chunk_size, circ_buffer_start);
            memcpy(encoded_buf.data(), circ_buffer.data() + circ_buffer_start, first_chunk_size);
            ALOGV("Second chunk size: %d", frame_size - first_chunk_size);
            memcpy(encoded_buf.data() + first_chunk_size,
                    circ_buffer.data(), frame_size - first_chunk_size);
        }

        if (dumpFD > 0 && is_audio_dump_enable)
        {
            int ret = 0;
            if (CODEC_TYPE == OPUS) {
                unsigned char header[8] = {0};
                header[3] = 0x50;
                ret = write(dumpFD, header, 8);
                if (ret <= 0) ALOGI("write dump file header fail! %s", strerror(errno));
            }
            ret = write(dumpFD, encoded_buf.data(), frame_size);
            if (ret <= 0) ALOGI("write dump file fail! %s", strerror(errno));
        }

        RemoteAudioDecoder* decoder = decoderInstance.getDecoder();
        int decodeRet = decoder->Decode(encoded_buf.data(), frame_size,
                decoded_buf.data(), decoded_size);
        if (decodeRet != decoded_size)
        {
            decode_errors++;
            ALOGV("Error with raw data decode, decodeRet=%d decode_errors=%d",
                    decodeRet, decode_errors);
        }
        memcpy((uint8_t *)buffer + bytes_read, decoded_buf.data(), decoded_size);
        ALOGV("circ_buffer_start was at %d", circ_buffer_start);
        circ_buffer_start = (circ_buffer_start + frame_size) % buff_size;
        ALOGV("circ_buffer_start now at %d", circ_buffer_start);

        if (pcmFD > 0 && is_audio_dump_enable)
        {
            int ret = write(pcmFD, decoded_buf.data(), decoded_size);
            if (ret <= 0)
                ALOGI("write pcm file fail! %s", strerror(errno));
            else
                decoded_total_bytes += decoded_size;
        }

#ifdef FOS_LE_VOICE_DATA_QUALIFIER_BLUETOOTH_DEF
        if (voice_qualifier)
        {
            voice_qualifier->detect((int8_t *)(decoded_buf.data()));
        }
#endif
        bytes_read += decoded_size;
        chunk_size -= frame_size;
        if (circ_buffer_start == circ_buffer_end)
        {
            ALOGV("Resetting both start and end. Both equal %d", circ_buffer_end);
            circ_buffer_start = 0;
            circ_buffer_end = 0;
            chunk_size = 0;
        }
    }
    ALOGV("Done decode");
    return bytes_read;
}

static uint32_t in_get_input_frames_lost(struct audio_stream_in *stream)
{
    return input_frames_lost;
}

static int in_get_capture_position(const struct audio_stream_in *stream,
        int64_t *frames, int64_t *time)
{
    return 0;
}

static int in_add_audio_effect(const struct audio_stream *stream, effect_handle_t effect)
{
    return 0;
}

static int in_remove_audio_effect(const struct audio_stream *stream, effect_handle_t effect)
{
    return 0;
}

static int adev_open_output_stream(struct audio_hw_device *dev,
                                   audio_io_handle_t handle,
                                   audio_devices_t devices,
                                   audio_output_flags_t flags,
                                   struct audio_config *config,
                                   struct audio_stream_out **stream_out,
                                   const char *address __unused)
{
    //struct stub_audio_device *ladev = (struct stub_audio_device *)dev;
    struct stub_stream_out *out;

    out = (struct stub_stream_out *)calloc(1, sizeof(struct stub_stream_out));
    if (!out)
        return -ENOMEM;

    out->stream.common.get_sample_rate = out_get_sample_rate;
    out->stream.common.set_sample_rate = out_set_sample_rate;
    out->stream.common.get_buffer_size = out_get_buffer_size;
    out->stream.common.get_channels = out_get_channels;
    out->stream.common.get_format = out_get_format;
    out->stream.common.set_format = out_set_format;
    out->stream.common.standby = out_standby;
    out->stream.common.dump = out_dump;
    out->stream.common.set_parameters = out_set_parameters;
    out->stream.common.get_parameters = out_get_parameters;
    out->stream.common.add_audio_effect = out_add_audio_effect;
    out->stream.common.remove_audio_effect = out_remove_audio_effect;
    out->stream.get_latency = out_get_latency;
    out->stream.set_volume = out_set_volume;
    out->stream.write = out_write;
    out->stream.get_render_position = out_get_render_position;
    out->stream.get_next_write_timestamp = out_get_next_write_timestamp;

    *stream_out = &out->stream;
    return 0;
}

static void adev_close_output_stream(struct audio_hw_device *dev,
                                     struct audio_stream_out *stream)
{
    circ_buffer.clear();
    RemoteAudioDecoder* decoder = decoderInstance.getDecoder();
    if (decoder != NULL) {
        if (decoder->DecoderDeinit() < 0)
            ALOGE("Error deinitializing decoder");
        decoderInstance.resetDecoder();
    }
    free(stream);
}

static int adev_set_parameters(struct audio_hw_device *dev, const char *kvpairs)
{
    status_t status = NO_ERROR;
    android::String8 key, value;
    AudioParameter params = AudioParameter(android::String8(kvpairs));

    key = android::String8(PARAM_VOICE_SEARCH_VID);
    if (params.get(key, value) == NO_ERROR) {
        mSearchSourceVid = value;
    }

    key = android::String8(PARAM_VOICE_SEARCH_PID);
    if (params.get(key, value) == NO_ERROR) {
        mSearchSourcePid = value;
    }


    key = android::String8(PARAM_VOICE_SEARCH_SERIAL);
    if (params.get(key, value) == NO_ERROR) {
       mSearchSourceSerial = value;
    }

    return status;
}

static char * adev_get_parameters(const struct audio_hw_device *dev,
                                  const char *keys)
{
    AudioParameter params = AudioParameter(android::String8(keys));
    AudioParameter out_params = AudioParameter();
    android::String8 value, key;

    key = android::String8(PARAM_VOICE_SEARCH_VID);
    if (params.get(key, value) == NO_ERROR) {
        out_params.add(key, android::String8(mSearchSourceVid));
    }

    key = android::String8(PARAM_VOICE_SEARCH_PID);
    if (params.get(key, value) == NO_ERROR) {
        out_params.add(key, android::String8(mSearchSourcePid));
    }

    key = android::String8(PARAM_VOICE_SEARCH_SERIAL);
    if (params.get(key, value) == NO_ERROR) {
        out_params.add(key, android::String8(mSearchSourceSerial));
    }

    return strdup(out_params.toString().string());
}

static int adev_init_check(const struct audio_hw_device *dev)
{
    return 0;
}

static int adev_set_voice_volume(struct audio_hw_device *dev, float volume)
{
    return -ENOSYS;
}

static int adev_set_master_volume(struct audio_hw_device *dev, float volume)
{
    return -ENOSYS;
}

static int adev_get_master_volume(struct audio_hw_device *dev, float *volume)
{
    return -ENOSYS;
}

static int adev_set_master_mute(struct audio_hw_device *dev, bool muted)
{
    return -ENOSYS;
}

static int adev_get_master_mute(struct audio_hw_device *dev, bool *muted)
{
    return -ENOSYS;
}

static int adev_set_mode(struct audio_hw_device *dev, audio_mode_t mode)
{
    return 0;
}

static int adev_set_mic_mute(struct audio_hw_device *dev, bool state)
{
    return -ENOSYS;
}

static int adev_get_mic_mute(const struct audio_hw_device *dev, bool *state)
{
    return -ENOSYS;
}

static size_t adev_get_input_buffer_size(const struct audio_hw_device *dev,
                                         const struct audio_config *config)
{
    return 320;
}

static int adev_open_input_stream(struct audio_hw_device *dev,
                                  audio_io_handle_t handle,
                                  audio_devices_t devices,
                                  struct audio_config *config,
                                  struct audio_stream_in **stream_in,
                                  audio_input_flags_t flags __unused,
                                  const char *address __unused,
                                  audio_source_t source __unused)
{
    //struct stub_audio_device *ladev = (struct stub_audio_device *)dev;
    struct audio_stream_in *in = NULL;
    int ret = 0;
    RemoteAudioCodecType type;
    in = (struct audio_stream_in *)calloc(1, sizeof(struct audio_stream_in));
    if (!in)
    {
        ALOGE("Allocate audio_stream_in fails, errno:%d", errno);
        return -ENOMEM;
    }

    /*
     * Open bleremote_audio if it's never been opened.
     * Keep it opened. Do not close it to avoid closing the bleremote_audio
     * unexpectedly in the case that audio open and close more than one active
     * input stream concurrently.
     */
    if (bt_socket == -1) {
        ALOGE("Open bleremote_audio");
        bt_socket = open("/dev/bleremote_audio", O_RDONLY);
        if (bt_socket == -1)
        {
            ALOGE("BT socket open fails, errno:%d", errno);
            ret = -ENODEV;
            goto err_open;
        }
    }
    ALOGD("BT bleremote_audio opened, bt_socket %d", bt_socket);
    type = getCodecType(bt_socket);
#if defined(SUPPORT_ODM_CODEC)
    bool odmEnableByProperty = property_get_bool(REMOTE_AUDIO_ENABLE_PROP, false);
    if (!odmEnableByProperty) {
        ALOGV("ODM Codec is not supported now.");
        is_odm_codec_enabled = false;
    } else {
        ALOGV("ODM Codec is supported now.");
        is_odm_codec_enabled = true;
    }
#else
    is_odm_codec_enabled = false;
#endif

    if (type == CODECTYPE_UNKNOWN || type == CODECTYPE_ERROR) {
        ALOGW("UNKNOWN Codec or Error Reading Type. Set it OPUS");
        type = OPUS;
    }

    if (type != ODM) {
        ALOGV("IOCTL Reading Codec Type  : %d", type);
        int status = updateCodecParameters(type);
        CODEC_TYPE = type;
        if (status == UPDATE_PARAMETER_OK) {
            decoderInstance.initDecoder(type, channel_num, buff_size, frame_size,
                    decoded_size, sample_rate);
            if (!decoderInstance.getDecoder()) {
                ret = -ENOMEM;
                goto err_open;
            }
        } else {
            ALOGE("Error updating codec parameters");
            goto err_open;
        }
        is_odm_codec_enabled = false;
    }

    circ_buffer_start = 0;
    circ_buffer_end = 0;
    decoded_total_bytes = 0;
    raw_read_errors = 0;
    decode_errors = 0;
    buff_underflow_errors = 0;
    buff_overflow_errors = 0;

    in->common.get_sample_rate = in_get_sample_rate;
    in->common.set_sample_rate = in_set_sample_rate;
    in->common.get_buffer_size = in_get_buffer_size;
    in->common.get_channels = in_get_channels;
    in->common.get_format = in_get_format;
    in->common.set_format = in_set_format;
    in->common.standby = in_standby;
    in->common.dump = in_dump;
    in->common.set_parameters = in_set_parameters;
    in->common.get_parameters = in_get_parameters;
    in->common.add_audio_effect = in_add_audio_effect;
    in->common.remove_audio_effect = in_remove_audio_effect;
    in->set_gain = in_set_gain;
    in->read = in_read;
    in->get_input_frames_lost = in_get_input_frames_lost;
    in->get_capture_position = in_get_capture_position;

#if defined(SUPPORT_ODM_CODEC)
    if (is_odm_codec_enabled && type == ODM) {
        ALOGI("ODM Codec Enable");
        odm_audio = (struct audio_stream_in_odm *)calloc(1, sizeof(struct audio_stream_in_odm));
        if (!odm_audio)
        {
            ALOGE("Allocate odm_audio fails, errno:%d", errno);
            return -ENOMEM;
        }

        odm_audio->ftv_odm_in.common.get_sample_rate = ftv_odm_in_get_sample_rate;
        odm_audio->ftv_odm_in.common.set_sample_rate = ftv_odm_in_set_sample_rate;
        odm_audio->ftv_odm_in.common.get_buffer_size = ftv_odm_in_get_buffer_size;
        odm_audio->ftv_odm_in.common.get_channels = ftv_odm_in_get_channels;
        odm_audio->ftv_odm_in.common.get_format = ftv_odm_in_get_format;
        odm_audio->ftv_odm_in.common.set_format = ftv_odm_in_set_format;
        odm_audio->ftv_odm_in.common.standby = ftv_odm_in_standby;
        odm_audio->ftv_odm_in.common.dump = ftv_odm_in_dump;
        odm_audio->ftv_odm_in.common.set_parameters = ftv_odm_in_set_parameters;
        odm_audio->ftv_odm_in.common.get_parameters = ftv_odm_in_get_parameters;
        odm_audio->ftv_odm_in.common.add_audio_effect = ftv_odm_in_add_audio_effect;
        odm_audio->ftv_odm_in.common.remove_audio_effect = ftv_odm_in_remove_audio_effect;
        odm_audio->ftv_odm_in.set_gain = ftv_odm_in_set_gain;
        odm_audio->ftv_odm_in.read = ftv_odm_in_read;
        odm_audio->ftv_odm_in.get_input_frames_lost = ftv_odm_in_get_input_frames_lost;
        odm_audio->ftv_odm_in.get_capture_position = ftv_odm_in_get_capture_position;
        odm_audio->ftv_odm_init_check = ftv_odm_init_check;
        odm_audio->ftv_odm_close_input_stream = ftv_odm_adev_close_input_stream;
        in = &odm_audio->ftv_odm_in;
        ftv_odm_init_check(dev);
    }
#endif

    *stream_in = in;

    is_audio_dump_enable = property_get_bool(REMOTE_AUDIO_DUMP_ENABLE_PROP, false);

	if (is_audio_dump_enable) {
	    dumpFD = open("/data/audio_BT_dump.bin", O_RDWR|O_CREAT|O_TRUNC, S_IRWXU);
	    ALOGI("open audio_BT_dump.bin %d", dumpFD);
	    if (dumpFD < 0)
	        ALOGE("open audio_BT_dump.bin fail: %s", strerror(errno));

	    pcmFD = open("/data/audio_BT_dump.pcm", O_RDWR|O_CREAT|O_TRUNC, S_IRWXU);
	    ALOGI("open audio_BT_dump.pcm %d", pcmFD);
	    if (pcmFD < 0)
	        ALOGE("open audio_BT_dump.pcm fail: %s", strerror(errno));
	}

#ifdef FOS_LE_VOICE_DATA_QUALIFIER_BLUETOOTH_DEF
    if (voice_qualifier)
        voice_qualifier->start();
#endif

    return 0;

err_open:
    VLOGC("Vlog", "remote-wireless", "bt-ble-voicesearch", "raw-open-failed", 1, "count", NULL);
    if (bt_socket > 0)
        close(bt_socket);
    if (in != NULL)
        free(in);
    RemoteAudioDecoder* decoder = decoderInstance.getDecoder();
    if (decoder != NULL) {
        if (decoder->DecoderDeinit() < 0)
            ALOGE("Error deinitializing decoder");
        decoderInstance.resetDecoder();
    }
    *stream_in = NULL;
    bt_socket = -1;
    in = NULL;
    return ret;
}

#if defined(DEBUG_DUMP_BT_VOICE_WAVE)
static void save_wave_file_header(uint32_t size)
{
    if (waveFD < 0)
        return;

    // See http://soundfile.sapp.org/doc/WaveFormat/
    int8_t header[44];
    uint32_t total_size = size + 44;
    uint32_t byte_rate = OPUS_SAMPLE_RATE * 1 * 16 / 8;

    // ChunkID - Contains the letters "RIFF" in ASCII form (0x52494646 big-endian form).
    header[0] = 'R';
    header[1] = 'I';
    header[2] = 'F';
    header[3] = 'F';
    // ChunkSize - 36 + SubChunk2Size, or more precisely:
    //             4 + (8 + SubChunk1Size) + (8 + SubChunk2Size)
    header[4] = (int8_t) (total_size & 0xff);
    header[5] = (int8_t) ((total_size >> 8) & 0xff);
    header[6] = (int8_t) ((total_size >> 16) & 0xff);
    header[7] = (int8_t) ((total_size >> 24) & 0xff);
    // Format - Contains the letters "WAVE" (0x57415645 big-endian form).
    header[8] = 'W';
    header[9] = 'A';
    header[10] = 'V';
    header[11] = 'E';
    // Subchunk1ID - Contains the letters "fmt " (0x666d7420 big-endian form).
    header[12] = 'f';
    header[13] = 'm';
    header[14] = 't';
    header[15] = ' ';
    // Subchunk1Size - 16 for PCM.
    header[16] = 16;  // 4 bytes: size of 'fmt ' chunk
    header[17] = 0;
    header[18] = 0;
    header[19] = 0;
    // AudioFormat - PCM = 1 (i.e. Linear quantization)
    header[20] = 1;
    header[21] = 0;
    // NumChannels - Mono = 1, Stereo = 2, etc.
    header[22] = 1;
    header[23] = 0;
    // SampleRate - 8000, 44100, 16000, etc.
    header[24] = (int8_t) (OPUS_SAMPLE_RATE & 0xff);
    header[25] = (int8_t) ((OPUS_SAMPLE_RATE >> 8) & 0xff);
    header[26] = (int8_t) ((OPUS_SAMPLE_RATE >> 16) & 0xff);
    header[27] = (int8_t) ((OPUS_SAMPLE_RATE >> 24) & 0xff);
    // ByteRate - SampleRate * NumChannels * BitsPerSample/8
    header[28] = (int8_t) (byte_rate & 0xff);
    header[29] = (int8_t) ((byte_rate >> 8) & 0xff);
    header[30] = (int8_t) ((byte_rate >> 16) & 0xff);
    header[31] = (int8_t) ((byte_rate >> 24) & 0xff);
    // BlockAlign - NumChannels * BitsPerSample/8
    header[32] = (int8_t) (1 * 16 / 8);
    header[33] = 0;
    // BitsPerSample - 8 bits = 8, 16 bits = 16, etc.
    header[34] = 16;
    header[35] = 0;
    // Subchunk2ID - Contains the letters "data" (0x64617461 big-endian form).
    header[36] = 'd';
    header[37] = 'a';
    header[38] = 't';
    header[39] = 'a';
    // Subchunk2Size - NumSamples * NumChannels * BitsPerSample/8
    header[40] = (int8_t) (size & 0xff);
    header[41] = (int8_t) ((size >> 8) & 0xff);
    header[42] = (int8_t) ((size >> 16) & 0xff);
    header[43] = (int8_t) ((size >> 24) & 0xff);

    lseek(waveFD, 0, SEEK_SET);
    write(waveFD, header, 44);
    close(waveFD);
    waveFD = -1;
}
#endif

static void adev_close_input_stream(struct audio_hw_device *dev,
                                   struct audio_stream_in *in)
{
    int ret = ioctl(bt_socket, BLEREMOTE_AUDIO_SEARCH_ENDED);
    ALOGI("adev_close_input_stream SEARCH_ENDED ret %d", ret);

#if defined(SUPPORT_ODM_CODEC)
    if (is_odm_codec_enabled && CODEC_TYPE == ODM) {
        ALOGV("ODM Codec Disable");
        ftv_odm_adev_close_input_stream(dev, in);
        if (odm_audio != NULL) {
            free(odm_audio);
            odm_audio = NULL;
        }
    }
#endif
    if (in != NULL)
        free(in);

    circ_buffer.clear();

	if (is_audio_dump_enable) {
    	if (dumpFD > 0)
    	{
        	close(dumpFD);
        	dumpFD = -1;
    	}

    	if (pcmFD > 0)
    	{
        	close(pcmFD);
        	pcmFD = -1;
    	}
	}

#ifdef FOS_LE_VOICE_DATA_QUALIFIER_BLUETOOTH_DEF
    if (voice_qualifier)
        voice_qualifier->stop();
#endif

    if (raw_read_errors || decode_errors || buff_underflow_errors || buff_overflow_errors)
    {
        vitals_extended_data extendedData = {{0}, {}};
        ALOGE("raw_read_errors=%d decode_errors=%d buff_underflow_errors=%d overflow_errors=%d",
              raw_read_errors, decode_errors, buff_underflow_errors, buff_overflow_errors);

        VLOGE_SET(&extendedData, "raw-read-errors", std::to_string(raw_read_errors).c_str(),
                  VITALS_EXT_DIMENSION);
        VLOGE_SET(&extendedData, "raw-decode-errors", std::to_string(decode_errors).c_str(),
                  VITALS_EXT_DIMENSION);
        VLOGE_SET(&extendedData, "buffer-underflow-errors",
                std::to_string(buff_underflow_errors).c_str(), VITALS_EXT_DIMENSION);
        VLOGE_SET(&extendedData, "buffer-overflow-errors", std::
                to_string(buff_overflow_errors).c_str(), VITALS_EXT_DIMENSION);
        VLOGEC("Vlog", "remote-wireless", "bt-ble-voicesearch",
                "process-errors-detected", 1, "count", NULL, &extendedData);
    }

    return;
}

static int adev_dump(const audio_hw_device_t *device, int fd)
{
    return 0;
}

static int adev_close(hw_device_t *device)
{
    free(device);

    ALOGV("Close BT socket");
    if (bt_socket > 0)
    {
        close(bt_socket);
        bt_socket = -1;
    }

    circ_buffer.clear();

    RemoteAudioDecoder* decoder = decoderInstance.getDecoder();
    if (decoder != NULL) {
        if (decoder->DecoderDeinit() < 0)
            ALOGE("Error deinitializing decoder");
        decoderInstance.resetDecoder();
    }

#ifdef FOS_LE_VOICE_DATA_QUALIFIER_BLUETOOTH_DEF
    if (voice_qualifier)
    {
        delete voice_qualifier;
        voice_qualifier = nullptr;
    }
#endif

    return 0;
}

static int adev_open(const hw_module_t* module, const char* name,
                     hw_device_t** device)
{
    ALOGD("btle adev_open begin");
    if (strcmp(name, AUDIO_HARDWARE_INTERFACE) != 0)
        return -EINVAL;

    adev = (struct stub_audio_device *) calloc(1, sizeof(struct stub_audio_device));
    if (!adev)
        return -ENOMEM;

    adev->device.common.tag = HARDWARE_DEVICE_TAG;
    adev->device.common.version = AUDIO_DEVICE_API_VERSION_2_0;
    adev->device.common.module = (struct hw_module_t *) module;
    adev->device.common.close = adev_close;

    adev->device.init_check = adev_init_check;
    adev->device.set_voice_volume = adev_set_voice_volume;
    adev->device.set_master_volume = adev_set_master_volume;
    adev->device.get_master_volume = adev_get_master_volume;
    adev->device.set_master_mute = adev_set_master_mute;
    adev->device.get_master_mute = adev_get_master_mute;
    adev->device.set_mode = adev_set_mode;
    adev->device.set_mic_mute = adev_set_mic_mute;
    adev->device.get_mic_mute = adev_get_mic_mute;
    adev->device.set_parameters = adev_set_parameters;
    adev->device.get_parameters = adev_get_parameters;
    adev->device.get_input_buffer_size = adev_get_input_buffer_size;
    adev->device.open_output_stream = adev_open_output_stream;
    adev->device.close_output_stream = adev_close_output_stream;
    adev->device.open_input_stream = adev_open_input_stream;
    adev->device.close_input_stream = adev_close_input_stream;
    adev->device.dump = adev_dump;

    *device = &adev->device.common;

#ifdef FOS_LE_VOICE_DATA_QUALIFIER_BLUETOOTH_DEF
    voice_qualifier = new VoiceDataQualifier(sample_rate, decoded_size);
#endif

    ALOGD("btle adev_open exit");
    return 0;
}

static struct hw_module_methods_t hal_module_methods = {
    .open = adev_open,
};

struct audio_module HAL_MODULE_INFO_SYM = {
    .common = {
        .tag = HARDWARE_MODULE_TAG,
        .module_api_version = AUDIO_MODULE_API_VERSION_0_1,
        .hal_api_version = HARDWARE_HAL_API_VERSION,
        .id = AUDIO_HARDWARE_MODULE_ID,
        .name = "OPUS Audio HAL",
        .author = "The Android Open Source Project",
        .methods = &hal_module_methods,
    },
};
