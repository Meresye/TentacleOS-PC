#pragma once
#include "esp_err.h"
typedef void *temperature_sensor_handle_t;
typedef struct { float range_min; float range_max; } temperature_sensor_config_t;
#define TEMPERATURE_SENSOR_CONFIG_DEFAULT(minimum, maximum) ((temperature_sensor_config_t){(float)(minimum), (float)(maximum)})
static inline esp_err_t temperature_sensor_install(const temperature_sensor_config_t *config, temperature_sensor_handle_t *out) { (void)config; if (out) *out = NULL; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t temperature_sensor_enable(temperature_sensor_handle_t sensor) { (void)sensor; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t temperature_sensor_uninstall(temperature_sensor_handle_t sensor) { (void)sensor; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t temperature_sensor_get_celsius(temperature_sensor_handle_t sensor, float *celsius) { (void)sensor; if (celsius) *celsius = 0.0f; return ESP_ERR_NOT_SUPPORTED; }