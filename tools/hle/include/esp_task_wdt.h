// Copyright (c) 2025 HIGH CODE LLC
//
// TentacleOS is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// TentacleOS is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with TentacleOS. If not, see <https://www.gnu.org/licenses/>.

#ifndef HLE_ESP_TASK_WDT_H
#define HLE_ESP_TASK_WDT_H

#include "esp_err.h"

static inline esp_err_t esp_task_wdt_add(void *task_handle)
{
    (void)task_handle;
    return ESP_OK;
}

static inline esp_err_t esp_task_wdt_reset(void)
{
    return ESP_OK;
}

#endif