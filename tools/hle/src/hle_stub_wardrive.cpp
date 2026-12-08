#include "wardrive.h"
#include <cstring>
extern "C" esp_err_t wardrive_start(uint8_t band) { (void)band; return ESP_ERR_NOT_SUPPORTED; }
extern "C" void wardrive_stop(void) {}
extern "C" void wardrive_pause(bool paused) { (void)paused; }
extern "C" void wardrive_get_status(wardrive_status_t *out_status) { if (out_status) std::memset(out_status, 0, sizeof(*out_status)); }
extern "C" bool wardrive_is_running(void) { return false; }