#pragma once

#include "nvs_flash.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef enum { NVS_TYPE_U8 = 0, NVS_TYPE_I8, NVS_TYPE_U16, NVS_TYPE_I16,
               NVS_TYPE_U32, NVS_TYPE_I32, NVS_TYPE_U64, NVS_TYPE_I64,
               NVS_TYPE_STR, NVS_TYPE_BLOB, NVS_TYPE_ANY } nvs_type_t;
typedef void *nvs_iterator_t;
typedef struct { char namespace_name[16]; char key[16]; nvs_type_t type; } nvs_entry_info_t;
static inline esp_err_t nvs_entry_find(const char *partition, const char *name_space,
                                       nvs_type_t type, nvs_iterator_t *iterator) {
    (void)partition; (void)name_space; (void)type; if (iterator) *iterator = NULL;
    return ESP_ERR_NOT_SUPPORTED;
}
static inline esp_err_t nvs_entry_next(nvs_iterator_t *iterator) {
    if (iterator) *iterator = NULL;
    return ESP_ERR_NOT_FOUND;
}
static inline void nvs_entry_info(nvs_iterator_t iterator, nvs_entry_info_t *info) {
    (void)iterator; if (info) memset(info, 0, sizeof(*info));
}
static inline void nvs_release_iterator(nvs_iterator_t iterator) { (void)iterator; }

#ifdef __cplusplus
}
#endif