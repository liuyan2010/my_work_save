/*
 * Copyright (c) 2018-2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifndef _LIBS_LOG_AMAZON_LOG_H
#define _LIBS_LOG_AMAZON_LOG_H

#include <stddef.h>

#define PARAM_VOICE_SEARCH_VID "search_source_vid"
#define PARAM_VOICE_SEARCH_PID "search_source_pid"
#define PARAM_VOICE_SEARCH_SERIAL "search_source_serial"

#ifdef __cplusplus
extern "C" {
#endif

// Metrics
#ifndef MLOG
#define MLOG(prio, tag, mprio, domain, src, fmt, ...) \
    __metrics_log_print(prio, tag, mprio, domain, src, fmt, __VA_ARGS__)
#endif

#ifndef MLOG_V2
#define MLOG_V2(prio, tag, group_id, schema_id, sampling, fmt, ...) \
    __metrics_log_print_v2(prio, tag, group_id, schema_id, sampling, fmt, __VA_ARGS__)
#endif

#ifndef MLOG_EMP
#define MLOG_EMP(prio, tag, mprio, domain, src, fmt, ...) \
    __engagement_metrics_log_print(prio, tag, mprio, domain, src, fmt, __VA_ARGS__)
#endif

typedef enum amazon_log_id {
  AMZ_LOG_ID_METRICS = 8,
  AMZ_LOG_ID_VITALS,

  AMZ_LOG_ID_MAX
} amz_log_id_t;

typedef enum metrics_prio {
    METRICS_PRIORITY_MIN = 0,
    METRICS_PRIORITY_HIGH = 0,
    METRICS_PRIORITY_NORMAL = 1,
    METRICS_PRIORITY_COUNTER = 2,
    METRICS_PRIORITY_TIMER = 3,
    METRICS_PRIORITY_DISCRETE = 4,
    METRICS_PRIORITY_NON_ANONYMOUS = 5,

    METRICS_PRIORITY_MAX
} metrics_prio_t;

int __metrics_log_print(int prio, const char *tag, int mprio, const char *domain, const char *src, const char *fmt, ...)
#if defined(__GNUC__)
    __attribute__((__format__(printf, 6, 7)))
#endif
    ;

int __metrics_log_print_v2(int prio, const char *tag, const char *group_id, const char *schema_id, int sampling, const char *fmt, ...)
#if defined(__GNUC__)
    __attribute__((__format__(printf, 6, 7)))
#endif
    ;

int __engagement_metrics_log_print(int prio, const char *tag, int mprio, const char *domain, const char *src, const char *fmt, ...)
#if defined(__GNUC__)
    __attribute__((__format__(printf, 6, 7)))
#endif
    ;

/* --------------------------------------------------------------------- */

// Vitals
/* vital counter */
#ifndef VLOGC
#define VLOGC(tag, program, source, key, cv, unit, metadata) \
    __vitals_log_print(tag, program, source, key, cv, unit, metadata, VITALS_NORMAL, true)
#endif
/* vital timer */
#ifndef VLOGT
#define VLOGT(tag, program, source, key, tv, unit, metadata) \
    __vitals_log_print(tag, program, source, key, tv, unit, metadata, VITALS_NORMAL, false)
#endif
/*vital extended counter*/
#ifndef VLOGEC
#define VLOGEC(tag, program, source, key, cv, unit, metadata, ext) \
        __vitals_log_ext_print(tag, program, source, key, cv, unit, metadata, ext, VITALS_NORMAL, true)
#endif
/*vital extended timer */
#ifndef VLOGET
#define VLOGET(tag, program, source, key, cv, unit, metadata, ext) \
        __vitals_log_ext_print(tag, program, source, key, cv, unit, metadata, ext, VITALS_NORMAL, false)
#endif
/*vital extended counter V2, uses Amazon Minerva pipeline*/
#ifndef VLOGEC_V2
#define VLOGEC_V2(tag, group_id, schema_id, program, source, key, cv, unit, metadata, ext) \
        __vitals_log_ext_print_v2(tag, group_id, schema_id, program, source, key, cv, unit, \
            metadata, ext, VITALS_NORMAL, true)
#endif
/*vital extended timer V2, uses Amazon Minerva pipeline*/
#ifndef VLOGET_V2
#define VLOGET_V2(tag, group_id, schema_id, program, source, key, cv, unit, metadata, ext) \
        __vitals_log_ext_print_v2(tag, group_id, schema_id, program, source, key, cv, unit, \
            metadata, ext, VITALS_NORMAL, false)
#endif
/* Used to set vitals_extended_data
 * Note: vitals_extended_data struct has to be intitialized/memset to 0 prior to usage
 */
#ifndef VLOGE_SET
#define VLOGE_SET(ext_data, key, val, type) __vitals_log_ext_set_data(ext_data, key, val, type)
#endif

typedef enum {
    VITALS_NORMAL = 0,
    VITALS_FGTRACKING,
    VITALS_TIME_BUCKET,
} vitals_type;

/* Enum defining two extended fields in the vital log - Dimension and Metadata
 * It is used to index the two fields in vitals_extended_data struct
 */
typedef enum {
    VITALS_EXT_DIMENSION = 0,
    VITALS_EXT_META,
    VITALS_EXT_MAX
} vitals_ext_data_type;

/* Max key value pair each extended field can hold */
#define MAX_VITALS_DIMENSION_KEY_VALUE_PAIRS 5
#define MAX_VITALS_METADATA_KEY_VALUE_PAIRS 12
/* Max data size of "Key" and "Value" */
#define MAX_VITALS_DATA_SIZE 100

/* VLOGE_SET can be used to set the data in this struct
 * Note: struct has to be intitialized/memset to 0 prior to usage
 */
struct ext_data {
    char key[MAX_VITALS_DATA_SIZE+1];
    char val[MAX_VITALS_DATA_SIZE+1];
};

struct ext_type_data {
    struct ext_data keypair[MAX_VITALS_METADATA_KEY_VALUE_PAIRS];
};

typedef struct vitals_ext_data {
    /* Holds number of key-value pairs in each extended fields */
    size_t ext_size[VITALS_EXT_MAX];

    /* 'struct ext_type_data' and 'struct ext_data' depicts a 2D-array similar to
     * struct ext_data [VITALS_EXT_MAX][MAX_VITALS_KEY_VALUE_PAIRS], where row indexes to
     * extended field type and coulmn holds the key-value pair data
     */
    struct ext_type_data ext_type[VITALS_EXT_MAX];
} vitals_extended_data;

int __vitals_log_print(const char *tag, const char *program, const char *source, const char *key,
    double cv, const char *unit, const char *metadata, vitals_type type, int is_counter);
void __vitals_log_ext_set_data(vitals_extended_data *ext_data, const char *key, const char *val, vitals_ext_data_type type);
int __vitals_log_ext_print(const char *tag, const char *program, const char *source, const char *key,
    double cv, const char *unit, const char *metadata, const vitals_extended_data *ext_data, vitals_type type, int is_counter);
int __vitals_log_ext_print_v2(const char *tag, const char *group_id, const char *schema_id,
                                  const char *program, const char *source, const char *key,
                                  double cv, const char *unit, const char *metadata,
                                  const vitals_extended_data *ext_data, vitals_type type,
                                  int is_counter);

/* --------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif

#endif /* _LIBS_LOG_AMAZON_LOG_H */