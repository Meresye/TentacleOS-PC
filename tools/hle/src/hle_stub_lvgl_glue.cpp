#include "lvgl_glue.h"
#include <atomic>
#include <chrono>
#include <mutex>

static std::recursive_timed_mutex s_hle_lvgl_mutex;
static std::atomic<bool> s_hle_ready{false};
static bool s_hle_landscape = false;
extern "C" void lv_port_disp_init(void);
extern "C" esp_err_t st7789_init(void) {
    if (lv_display_get_default() == nullptr) {
        lv_port_disp_init();
    }
    return lv_display_get_default() != nullptr ? ESP_OK : ESP_ERR_NO_MEM;
}
extern "C" esp_err_t lvgl_glue_init(void) {
    if (lv_display_get_default() == nullptr) return ESP_ERR_INVALID_STATE;
    s_hle_ready.store(true);
    return ESP_OK;
}
extern "C" bool lvgl_glue_is_ready(void) { return s_hle_ready.load(); }
extern "C" bool lvgl_glue_lock(int timeout_ms) {
    if (timeout_ms < 0) { s_hle_lvgl_mutex.lock(); return true; }
    return s_hle_lvgl_mutex.try_lock_for(std::chrono::milliseconds(timeout_ms));
}
extern "C" void lvgl_glue_unlock(void) { s_hle_lvgl_mutex.unlock(); }
extern "C" void lvgl_glue_direct_begin(void) {}
extern "C" void lvgl_glue_direct_end(void) {}
extern "C" void lvgl_glue_wait_flush(uint32_t timeout_ms) { (void)timeout_ms; }
extern "C" bool lvgl_glue_toggle_rotation(void) { s_hle_landscape = !s_hle_landscape; return s_hle_landscape; }
extern "C" bool lvgl_glue_is_landscape(void) { return s_hle_landscape; }
extern "C" void lvgl_glue_capture_begin(lvgl_glue_strip_cb_t cb) { (void)cb; }
extern "C" void lvgl_glue_capture_end(void) {}
