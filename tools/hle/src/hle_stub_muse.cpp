#include "hb_muse_p4_service.h"
#include <cstring>
extern "C" esp_err_t hb_muse_p4_start(hb_muse_p4_operation_t operation) {
    (void)operation;
    return ESP_ERR_NOT_SUPPORTED;
}
extern "C" void hb_muse_p4_stop(void) {}
extern "C" void hb_muse_p4_key(bool pressed) { (void)pressed; }
extern "C" void hb_muse_p4_view(hb_muse_p4_view_t *out) { if (out) std::memset(out, 0, sizeof(*out)); }
extern "C" bool hb_muse_p4_is_active(void) { return false; }