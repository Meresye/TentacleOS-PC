#pragma once

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

typedef uint32_t esp_paddr_t;
typedef int mmu_target_t;

#define MMU_TARGET_PSRAM0 0
#define MMU_MEM_CAP_EXEC 0x01u
#define MMU_MEM_CAP_READ 0x02u
#define ESP_MMU_MMAP_FLAG_PADDR_SHARED 0x01u

static inline esp_err_t esp_mmu_vaddr_to_paddr(const void *address, esp_paddr_t *physical,
                                                mmu_target_t *target) {
    (void)address; if (physical) *physical = 0; if (target) *target = 0;
    return ESP_ERR_NOT_SUPPORTED;
}
static inline esp_err_t esp_mmu_map(esp_paddr_t physical, size_t size, mmu_target_t target,
                                    uint32_t capabilities, uint32_t flags, void **mapped) {
    (void)physical; (void)size; (void)target; (void)capabilities; (void)flags;
    if (mapped) *mapped = NULL;
    return ESP_ERR_NOT_SUPPORTED;
}
static inline esp_err_t esp_mmu_unmap(void *mapped) {
    (void)mapped;
    return ESP_ERR_NOT_SUPPORTED;
}