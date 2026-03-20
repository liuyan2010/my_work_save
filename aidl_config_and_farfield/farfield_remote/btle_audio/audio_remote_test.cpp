/*
 * Copyright (c) 2021 - 2025 Amazon.com, Inc. or its affiliates. All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

/*
 * The utility test for Amazon BTLE Audio HAL
 */
#include <sys/types.h>
#include <fcntl.h>

#include <hardware/audio.h>
#include <hardware/hardware.h>
#include <system/audio.h>


#include <cstdlib>
#include <cstring>

#include <unistd.h>

static int BUFF_SIZE = 640;
static int dumpFD = -1;

void usage() {
    printf("Usage:\n");
    printf("\tbtle_audio_hal_test [-f] [-l]\n\n");
    printf("\t\t-f\tThe file path and name to dump decoded voice data\n");
    printf("\t\t-l\tThe loop to read data. Default: 1000(20s).\n");
}

int safe_atoi(const char *buff) {
  char *end = NULL;
  int si = 0;
 
  errno = 0;
 
  const long sl = strtol(buff, &end, 10);
 
  if (end == buff) {
    fprintf(stderr, "%s: not a decimal number\n", buff);
  } else if ('\0' != *end) {
    fprintf(stderr, "%s: extra characters at end of input: %s\n", buff, end);
  } else if ((LONG_MIN == sl || LONG_MAX == sl) && ERANGE == errno) {
    fprintf(stderr, "%s out of range of type long\n", buff);
  } else if (sl > INT_MAX) {
    fprintf(stderr, "%ld greater than INT_MAX\n", sl);
  } else if (sl < INT_MIN) {
     fprintf(stderr, "%ld less than INT_MIN\n", sl);
  } else {
    si = (int)sl;
    /* Process si */
  }
  return si;
}

int main (int argc, char *argv[]) {
    unsigned int loop = 1000;
    int ret, opt;
    char file_path[256]={0};
    unsigned char buffer[BUFF_SIZE];
    ssize_t len = 0;
    audio_hw_device_t *hw_dev;
    const hw_module_t *module;
    audio_devices_t audio_dev = AUDIO_DEVICE_IN_REMOTE_SUBMIX;
    audio_stream_in *stream;

    while ((opt = getopt(argc, argv, "f:l:")) != -1) {
        switch (opt) {
            case 'f':
                strncpy(file_path, optarg, 256);
                break;
            case 'l':
                loop = safe_atoi(optarg);
                break;
            case '?':
                printf("invalid option:%c\n", optopt);
                printf("option err:%d\n\n", opterr);
                usage();
                break;
        }
    }

    if(strlen(file_path) == 0) {
        usage();
        return -1;
    }

    printf("Start test: %d\n", loop);
    printf("Set reading loop: %d\n", loop);

    dumpFD = open(file_path, O_RDWR|O_CREAT|O_TRUNC, S_IRWXU);
    printf("Open %s: %d\n", file_path, dumpFD);
    if (dumpFD < 0) {
        printf("open %s fail: %s\n", file_path, strerror(errno));
        return -1;
    }


    ret = hw_get_module_by_class(AUDIO_HARDWARE_MODULE_ID, "btle", &module);
    if (ret) {
        printf("Fail to load HAL lib\n");
        return -1;
    }
    ret = audio_hw_device_open(module, &hw_dev);
    if (ret) {
        printf("Fail to open HAL\n");
        return -1;
    }

    ret = hw_dev->open_input_stream(hw_dev,
                                    0,
                                    audio_dev,
                                    NULL,
                                    &stream,
                                    (audio_input_flags_t)0,
                                    NULL,
                                    (audio_source_t)0);
    if (ret) {
        printf("Fail to open stream\n");
        return -1;
    }

    while(loop-- > 0) {
       len = stream->read(NULL, buffer, BUFF_SIZE);
       if (len == BUFF_SIZE) {
           ret = write(dumpFD, buffer, len);
           if (ret <= 0) {
                printf("Fail to write dump file! %s\n", strerror(errno));
                return -1;
           }
       } else {
          printf("Underrun: read %zd data\n", len);
       }
    }
    hw_dev->close_input_stream(hw_dev,
                               stream);
    close(dumpFD);

    printf("End test\n");
    return 0;
}