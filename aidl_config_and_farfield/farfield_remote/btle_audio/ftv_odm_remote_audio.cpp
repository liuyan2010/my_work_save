/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#include "ftv_odm_remote_audio.h"

uint32_t ftv_odm_in_get_sample_rate(const struct audio_stream *stream) {
    return 0;
}
int ftv_odm_in_set_sample_rate(struct audio_stream *stream, uint32_t rate) {
    return 0;
}
size_t ftv_odm_in_get_buffer_size(const struct audio_stream *stream) {
    return 0;
}
audio_channel_mask_t ftv_odm_in_get_channels(const struct audio_stream *stream) {
    return AUDIO_CHANNEL_OUT_STEREO;
}
audio_format_t ftv_odm_in_get_format(const struct audio_stream *stream) {
    return AUDIO_FORMAT_PCM_16_BIT;
}
int ftv_odm_in_set_format(struct audio_stream *stream, audio_format_t format) {
    return 0;
}
int ftv_odm_in_standby(struct audio_stream *stream) {
    return 0;
}
int ftv_odm_in_dump(const struct audio_stream *stream, int fd) {
    return 0;
}
int ftv_odm_in_set_parameters(struct audio_stream *stream, const char *kvpairs) {
    return 0;
}
char *ftv_odm_in_get_parameters(const struct audio_stream *stream, const char *keys) {
    return nullptr;
}
int ftv_odm_in_add_audio_effect(const struct audio_stream *stream, effect_handle_t effect) {
    return 0;
}
int ftv_odm_in_remove_audio_effect(const struct audio_stream *stream, effect_handle_t effect) {
    return 0;
}
int ftv_odm_in_set_gain(struct audio_stream_in *stream, float gain) {
    return 0;
}
ssize_t ftv_odm_in_read(struct audio_stream_in *stream, void* buffer, size_t bytes) {
    return 0;
}
uint32_t ftv_odm_in_get_input_frames_lost(struct audio_stream_in *stream) {
    return 0;
}
int ftv_odm_in_get_capture_position(const struct audio_stream_in *stream, int64_t *frames, int64_t *time) {
    return 0;
}
void ftv_odm_adev_close_input_stream(struct audio_hw_device *dev,
                                   struct audio_stream_in *in) {

}
int ftv_odm_init_check(struct audio_hw_device *dev) {
    return 0;
}