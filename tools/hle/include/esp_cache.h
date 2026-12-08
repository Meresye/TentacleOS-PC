#pragma once

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

#define ESP_CACHE_MSYNC_FLAG_DIR_C2M 0x01u
#define ESP_CACHE_MSYNC_FLAG_DIR_M2C 0x02u
#define ESP_CACHE_MSYNC_FLAG_TYPE_INST 0x04u

static inline esp_err_t esp_cache_msync(void *address, size_t size, uint32_t flags) {
    (void)address; (void)size; (void)flags;
    return ESP_OK;
}