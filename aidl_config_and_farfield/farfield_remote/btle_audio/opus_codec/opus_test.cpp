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

#define LOG_TAG "opus_dec_test"
//#define LOG_NDEBUG 0
#include <thread>
#include <sys/types.h>
#include <chrono>
#include <sys/stat.h>
#include <fcntl.h>

#include <cutils/log.h>
#include <utils/String8.h>

#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include "opus_codec.h"

void print_usage()
{
    printf("Usage: opus_test in_raw_opus_file out_pcm_file [framesize]\n  ");
}

#define LOCAL_CLEAN_UP()   \
                    if(fpin) fclose(fpin); \
                    if(fpout) fclose(fpout);

#define MAX_PACKET 1500
#define MAX_OUTBUFZISE 4096
#define DEFAULT_PACKSIZE 80
#define BUFF_SIZE 1600
#define FRAME_SIZE 80
#define DECODED_SIZE 640
#define SAMPLE_RATE 16000
#define CHANNELS 1
int main (int argc, char *argv[])
{
    FILE    *fpin, *fpout;
    TOpusDecoder *pdec = new TOpusDecoder(CHANNELS, BUFF_SIZE, FRAME_SIZE,
            DECODED_SIZE, SAMPLE_RATE);
    unsigned char inbuf[MAX_PACKET];
    int16_t outbuf[MAX_OUTBUFZISE];
    int insize, outsize, packsize;

    packsize = DEFAULT_PACKSIZE;
    if(argc<3) {
        print_usage();
        return 0;
    }
    if(argc>3)
        packsize = strtol(argv[3], NULL, 10);
    //open I/O files
    fpin = fopen(argv[1], "rb");
    fpout = fopen(argv[2], "wb");
    if(!fpin || !fpout) {
        LOCAL_CLEAN_UP();
        printf("Can not open input/output files\n");
        return -1;
    }
    //init decoder
    pdec->DecoderInit();
    if (!pdec->InitDecoderDone()) {
        LOCAL_CLEAN_UP();
        printf("Can not init decoder\n");
        return -1;
    }
    //decoding bit streams and output to file
    while(1) {
        insize = fread(inbuf, 1, packsize, fpin);
        if (insize <=0 ) {
            break;
        }
        outsize = pdec->Decode(inbuf, insize, outbuf, MAX_OUTBUFZISE);
        if (outsize>0) {
            fwrite(outbuf, 1, outsize, fpout);
        } else {
            printf("decode error. opus decode out size < 0\n");
            break;
        }
        if (insize != packsize || outsize != 640) {
            printf("insize=%d outsize=%d\n", insize, outsize);
        }
    }
    pdec->DecoderDeinit();
    delete pdec;
    pdec = nullptr;
    LOCAL_CLEAN_UP();
    return 0;
}