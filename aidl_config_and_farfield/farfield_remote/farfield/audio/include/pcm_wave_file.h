/*
 * Copyright (c) 2019 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifndef PCM_WAVE_FILE_H
#define PCM_WAVE_FILE_H

#include <stdint.h>
#include <stdio.h>
#include <cassert>
#include <cstring>
#include <string>

#include <android/log.h>

#define PWF_LOG_TAG "pcm_wave_file"

#define PWF_LOGI(...) __android_log_print(ANDROID_LOG_INFO, PWF_LOG_TAG, __VA_ARGS__)
#define PWF_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, PWF_LOG_TAG, __VA_ARGS__)
#define PWF_LOGW(...) __android_log_print(ANDROID_LOG_WARN, PWF_LOG_TAG, __VA_ARGS__)
#define PWF_LOGV(...) __android_log_print(ANDROID_LOG_VERBOSE, PWF_LOG_TAG, __VA_ARGS__)

#define ID_RIFF 0x46464952
#define ID_WAVE 0x45564157
#define ID_FMT 0x20746d66
#define ID_DATA 0x61746164

class PcmWaveFile {
   public:
    PcmWaveFile(const char* file_name) {
        assert(file_name != nullptr);
        assert(file_name[0] != 0);
        file_name_ = file_name;
    }

    ~PcmWaveFile() { Close(); }

    bool Close() {
        FILE* fp = write_fp_;

        bool result = true;

        if (fp) {
            // Write the actual header.
            WaveHeader header;
            ::std::memset(&header, 0, sizeof(header));

            header.riff_id = ID_RIFF;
            header.riff_sz = ftell(fp) - 8;
            header.riff_fmt = ID_WAVE;
            header.fmt_id = ID_FMT;
            header.fmt_sz = 16;
            header.audio_format = 1;
            header.num_channels = num_channels_;
            header.sample_rate = sampling_rate_;
            header.byte_rate = num_channels_ * 2 * sampling_rate_;
            header.block_align = num_channels_ * 2;
            header.bits_per_sample = 16;
            header.data_id = ID_DATA;
            header.data_sz = ftell(fp) - sizeof(header);

            fseek(fp, 0, SEEK_SET);
            if (1 != fwrite(&header, sizeof(header), 1, fp)) {
                PWF_LOGE("Cannot write header!\n");
                result = false;
            }
        } else {
            fp = read_fp_;
        }

        read_fp_ = nullptr;
        write_fp_ = nullptr;

        if (fp) {
            fclose(fp);
        }

        return result;
    }

    bool OpenWrite(int num_channels, int sampling_rate) {
        if (write_fp_ || read_fp_) {
            PWF_LOGE("Close must be called first!");
            return false;
        }
        write_fp_ = fopen(file_name_.c_str(), "wb");
        if (!write_fp_) {
            PWF_LOGE("Cannot open file [%s]!\n", file_name_.c_str());
            return false;
        }
        // Reserve space for the header.
        if (fseek(write_fp_, sizeof(WaveHeader), SEEK_SET)) {
            Close();
            PWF_LOGE("Cannot write file: [%s]!\n", file_name_.c_str());
            return false;
        }
        num_channels_ = num_channels;
        sampling_rate_ = sampling_rate;
        num_samples_ = 0;
        return true;
    }

    bool OpenRead() {
        if (write_fp_ || read_fp_) {
            PWF_LOGE("Close must be called first!");
            return false;
        }
        read_fp_ = fopen(file_name_.c_str(), "rb");
        if (!read_fp_) {
            PWF_LOGE("Cannot open file [%s]!\n", file_name_.c_str());
            return false;
        }

        // Read the header and make sure this is a PCM wave file.
        do {
            WaveHeader header;
            ::std::memset(&header, 0, sizeof(header));
            if (1 != fread(&header, sizeof(header), 1, read_fp_)) {
                PWF_LOGE("Cannot read file: [%s]!\n", file_name_.c_str());
                break;
            }

            if (ID_RIFF != header.riff_id) {
                PWF_LOGE("Invalid riff id!\n");
                break;
            }

            if (ID_WAVE != header.riff_fmt) {
                PWF_LOGE("Invalid riff format!\n");
                break;
            }

            if (ID_FMT != header.fmt_id) {
                PWF_LOGE("Invalid format id!\n");
                break;
            }

            if (1 != header.audio_format) {
                PWF_LOGE("Invalid audio format!\n");
                break;
            }

            if (16 != header.bits_per_sample) {
                PWF_LOGE("Invalid bits per sample!\n");
                break;
            }

            if (ID_DATA != header.data_id) {
                PWF_LOGE("Invalid data id!\n");
                break;
            }

            sampling_rate_ = header.sample_rate;
            num_samples_ = header.data_sz / 2;
            num_channels_ = header.num_channels;
            return true;
        } while (false);

        Close();
        return false;
    }

    bool WriteSample(int16_t sample) { return WriteSamples(&sample, 1); }

    bool WriteSamples(const int16_t* const samples, size_t count) {
        if (!write_fp_) {
            PWF_LOGE("File closed!\n");
            return false;
        }

        do {
            if (!samples) {
                PWF_LOGE("Bad samples buffer!\n");
                break;
            }

            if (count != fwrite(samples, sizeof(int16_t), count, write_fp_)) {
                PWF_LOGE("Cannot write file[%s]\n", file_name_.c_str());
                break;
            }

            num_samples_ += count;
            return true;
        } while (false);

        return true;
    }

    bool ReadSample(int16_t* sample) { return ReadSamples(sample, 1); }

    bool ReadSamples(int16_t* samples, size_t count) {
        if (!read_fp_) {
            PWF_LOGE("File closed!\n");
            return false;
        }

        do {
            if (count > (size_t)num_samples_) {
                PWF_LOGE("Not enough samples to read!\n");
                break;
            }

            if (!samples) {
                PWF_LOGE("Bad samples buffer!\n");
                break;
            }

            if (count != fread(samples, sizeof(int16_t), count, read_fp_)) {
                PWF_LOGE("Cannot read file[%s]\n", file_name_.c_str());
                break;
            }

            num_samples_ -= count;
            return true;
        } while (false);

        Close();
        return false;
    }

    int num_samples() const { return (write_fp_ || read_fp_) ? num_samples_ : -1; }
    int num_channels() const { return (write_fp_ || read_fp_) ? num_channels_ : -1; }
    int sampling_rate() const { return (write_fp_ || read_fp_) ? sampling_rate_ : -1; }

   private:
    struct WaveHeader {
        uint32_t riff_id;       // ID_RIFF
        uint32_t riff_sz;       // Riff chunk size
        uint32_t riff_fmt;      // ID_WAVE
        uint32_t fmt_id;        // ID_FMT
        uint32_t fmt_sz;        // Size of the format chunck
        uint16_t audio_format;  // 1 for PCM
        uint16_t num_channels;
        uint32_t sample_rate;
        uint32_t byte_rate;
        uint16_t block_align;  // 2=16-bit mono, 4=16-bit stereo
        uint16_t bits_per_sample;
        uint32_t data_id;  // ID_DATA
        uint32_t data_sz;  // Samples data length
    } __attribute__((packed, aligned(4)));

    ::std::string file_name_;
    FILE* write_fp_ = nullptr;
    FILE* read_fp_ = nullptr;
    int num_samples_ = 0;
    int num_channels_ = 0;
    int sampling_rate_ = 0;
};

#undef PWF_LOG_TAG
#undef PWF_LOGI
#undef PWF_LOGE
#undef PWF_LOGW
#undef PWF_LOGV

#endif  // sentinel
