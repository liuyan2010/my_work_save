/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#ifndef _FTV_ODM_REMOTE_AUDIO_H_
#define _FTV_ODM_REMOTE_AUDIO_H_
#include <stdint.h>

#include <sys/types.h>
#include <hardware/audio.h>

struct audio_stream_in_odm {
    struct audio_stream_in ftv_odm_in;
    int (*ftv_odm_init_check)(struct audio_hw_device *dev);

    void (*ftv_odm_close_input_stream)(struct audio_hw_device *dev,
                               struct audio_stream_in *stream_in);
};

typedef struct audio_stream_in_odm audio_stream_in_odm_t;

uint32_t ftv_odm_in_get_sample_rate(const struct audio_stream *stream);
int ftv_odm_in_set_sample_rate(struct audio_stream *stream, uint32_t rate);
size_t ftv_odm_in_get_buffer_size(const struct audio_stream *stream);
audio_channel_mask_t ftv_odm_in_get_channels(const struct audio_stream *stream);
audio_format_t ftv_odm_in_get_format(const struct audio_stream *stream);
int ftv_odm_in_set_format(struct audio_stream *stream, audio_format_t format);
int ftv_odm_in_standby(struct audio_stream *stream);
int ftv_odm_in_dump(const struct audio_stream *stream, int fd);
int ftv_odm_in_set_parameters(struct audio_stream *stream, const char *kvpairs);
char *ftv_odm_in_get_parameters(const struct audio_stream *stream, const char *keys);
int ftv_odm_in_add_audio_effect(const struct audio_stream *stream, effect_handle_t effect);
int ftv_odm_in_remove_audio_effect(const struct audio_stream *stream, effect_handle_t effect);
int ftv_odm_in_set_gain(struct audio_stream_in *stream, float gain);
ssize_t ftv_odm_in_read(struct audio_stream_in *stream, void* buffer, size_t bytes);
uint32_t ftv_odm_in_get_input_frames_lost(struct audio_stream_in *stream);
int ftv_odm_in_get_capture_position(const struct audio_stream_in *stream, int64_t *frames, int64_t *time);
void ftv_odm_adev_close_input_stream(struct audio_hw_device *dev,
                                   struct audio_stream_in *in);
int ftv_odm_init_check(struct audio_hw_device *dev);

#endif // _FTV_ODM_REMOTE_AUDIO_H_