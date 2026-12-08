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

#ifndef HLE_DRIVER_PULSE_CNT_H
#define HLE_DRIVER_PULSE_CNT_H

#include "esp_err.h"
typedef void *pcnt_unit_handle_t;
typedef void *pcnt_channel_handle_t;
typedef struct { int low_limit; int high_limit; } pcnt_unit_config_t;
typedef struct { uint32_t max_glitch_ns; } pcnt_glitch_filter_config_t;
typedef struct { int edge_gpio_num; int level_gpio_num; } pcnt_chan_config_t;
typedef enum { PCNT_CHANNEL_EDGE_ACTION_HOLD = 0, PCNT_CHANNEL_EDGE_ACTION_INCREASE = 1 } pcnt_channel_edge_action_t;
typedef enum { PCNT_CHANNEL_LEVEL_ACTION_KEEP = 0 } pcnt_channel_level_action_t;

static inline esp_err_t pcnt_new_unit(const pcnt_unit_config_t *c, pcnt_unit_handle_t *u)
{ (void)c; if (u) *u = NULL; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_unit_set_glitch_filter(pcnt_unit_handle_t u, const pcnt_glitch_filter_config_t *c)
{ (void)u; (void)c; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_new_channel(pcnt_unit_handle_t u, const pcnt_chan_config_t *c, pcnt_channel_handle_t *h)
{ (void)u; (void)c; if (h) *h = NULL; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_channel_set_edge_action(pcnt_channel_handle_t h, pcnt_channel_edge_action_t p, pcnt_channel_edge_action_t n)
{ (void)h; (void)p; (void)n; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_channel_set_level_action(pcnt_channel_handle_t h, pcnt_channel_level_action_t h0, pcnt_channel_level_action_t l0)
{ (void)h; (void)h0; (void)l0; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_unit_enable(pcnt_unit_handle_t u) { (void)u; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_unit_disable(pcnt_unit_handle_t u) { (void)u; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_unit_start(pcnt_unit_handle_t u) { (void)u; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_unit_stop(pcnt_unit_handle_t u) { (void)u; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_unit_clear_count(pcnt_unit_handle_t u) { (void)u; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_unit_get_count(pcnt_unit_handle_t u, int *count)
{ (void)u; if (count) *count = 0; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_del_channel(pcnt_channel_handle_t h) { (void)h; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t pcnt_del_unit(pcnt_unit_handle_t u) { (void)u; return ESP_ERR_NOT_SUPPORTED; }

#endif