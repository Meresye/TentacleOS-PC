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

#ifndef HLE_DRIVER_I2C_MASTER_H
#define HLE_DRIVER_I2C_MASTER_H

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

typedef void *i2c_master_bus_handle_t;
typedef void *i2c_master_dev_handle_t;

#define I2C_NUM_0 0
#define I2C_CLK_SRC_DEFAULT 0
#define I2C_ADDR_BIT_LEN_7 7

typedef struct {
    int i2c_port;
    int sda_io_num;
    int scl_io_num;
    int clk_source;
    int glitch_ignore_cnt;
    int intr_priority;
    int trans_queue_depth;
    struct { int enable_internal_pullup; } flags;
} i2c_master_bus_config_t;

typedef struct {
    uint16_t dev_addr_length;
    uint16_t device_address;
    uint32_t scl_speed_hz;
    uint32_t scl_wait_us;
} i2c_device_config_t;

static inline esp_err_t i2c_new_master_bus(const i2c_master_bus_config_t *config,
                                           i2c_master_bus_handle_t *bus)
{ (void)config; if (bus) *bus = NULL; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t i2c_master_bus_reset(i2c_master_bus_handle_t bus)
{ (void)bus; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t i2c_master_bus_add_device(i2c_master_bus_handle_t bus,
                                                   const i2c_device_config_t *config,
                                                   i2c_master_dev_handle_t *device)
{ (void)bus; (void)config; if (device) *device = NULL; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t i2c_master_bus_rm_device(i2c_master_dev_handle_t device)
{ (void)device; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t i2c_master_transmit(i2c_master_dev_handle_t device,
                                             const uint8_t *data, size_t size, int timeout_ms)
{ (void)device; (void)data; (void)size; (void)timeout_ms; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t i2c_master_transmit_receive(i2c_master_dev_handle_t device,
                                                     const uint8_t *write_data, size_t write_size,
                                                     uint8_t *read_data, size_t read_size,
                                                     int timeout_ms)
{ (void)device; (void)write_data; (void)write_size; (void)read_data; (void)read_size; (void)timeout_ms; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t i2c_master_probe(i2c_master_bus_handle_t bus, uint16_t address,
                                          int timeout_ms)
{ (void)bus; (void)address; (void)timeout_ms; return ESP_ERR_NOT_SUPPORTED; }

#endif