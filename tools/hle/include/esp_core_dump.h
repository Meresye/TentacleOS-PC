#pragma once
#include "esp_err.h"
typedef struct { char exc_task[16]; uint32_t exc_pc; struct { uint32_t mcause, mtval, ra, sp; } ex_info; } esp_core_dump_summary_t;
static inline esp_err_t esp_core_dump_get_summary(esp_core_dump_summary_t *summary) { (void)summary; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t esp_core_dump_image_check(void) { return ESP_ERR_NOT_FOUND; }
static inline esp_err_t esp_core_dump_image_erase(void) { return ESP_ERR_NOT_SUPPORTED; }