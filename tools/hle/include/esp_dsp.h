#pragma once
#include <stddef.h>
#include "esp_err.h"
#define CONFIG_DSP_MAX_FFT_SIZE 1024
static inline esp_err_t dsps_fft2r_init_fc32(float *table, int size) { (void)table; (void)size; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t dsps_wind_hann_f32(float *window, int length) { (void)window; (void)length; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t dsps_fft2r_fc32(float *data, int length) { (void)data; (void)length; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t dsps_bit_rev_fc32(float *data, int length) { (void)data; (void)length; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t dsps_cplx2reC_fc32(float *data, int length) { (void)data; (void)length; return ESP_ERR_NOT_SUPPORTED; }