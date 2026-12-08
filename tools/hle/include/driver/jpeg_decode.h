#pragma once
#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"
typedef void *jpeg_decoder_handle_t;
typedef enum { JPEG_DECODE_OUT_FORMAT_RGB565 = 0 } jpeg_decode_out_format_t;
typedef enum { JPEG_DEC_RGB_ELEMENT_ORDER_BGR = 0 } jpeg_decode_rgb_order_t;
typedef enum { JPEG_YUV_RGB_CONV_STD_BT601 = 0 } jpeg_yuv_rgb_conv_std_t;
typedef enum { JPEG_DEC_ALLOC_INPUT_BUFFER = 0, JPEG_DEC_ALLOC_OUTPUT_BUFFER = 1 } jpeg_decode_buffer_direction_t;
typedef struct { uint32_t timeout_ms; } jpeg_decode_engine_cfg_t;
typedef struct { jpeg_decode_out_format_t output_format; jpeg_decode_rgb_order_t rgb_order; jpeg_yuv_rgb_conv_std_t conv_std; } jpeg_decode_cfg_t;
typedef struct { jpeg_decode_buffer_direction_t buffer_direction; } jpeg_decode_memory_alloc_cfg_t;
typedef struct { uint32_t width, height; } jpeg_decode_picture_info_t;
static inline esp_err_t jpeg_new_decoder_engine(const jpeg_decode_engine_cfg_t *cfg, jpeg_decoder_handle_t *out) { (void)cfg; if (out) *out = NULL; return ESP_ERR_NOT_SUPPORTED; }
static inline void *jpeg_alloc_decoder_mem(size_t bytes, const jpeg_decode_memory_alloc_cfg_t *cfg, size_t *allocated) { (void)bytes; (void)cfg; if (allocated) *allocated = 0; return NULL; }
static inline esp_err_t jpeg_decoder_get_info(const uint8_t *input, uint32_t length, jpeg_decode_picture_info_t *info) { (void)input; (void)length; (void)info; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t jpeg_decoder_process(jpeg_decoder_handle_t decoder, const jpeg_decode_cfg_t *cfg, const uint8_t *input, uint32_t input_length, uint8_t *output, size_t output_size, uint32_t *decoded) { (void)decoder; (void)cfg; (void)input; (void)input_length; (void)output; (void)output_size; (void)decoded; return ESP_ERR_NOT_SUPPORTED; }
static inline esp_err_t jpeg_del_decoder_engine(jpeg_decoder_handle_t decoder) { (void)decoder; return ESP_ERR_NOT_SUPPORTED; }