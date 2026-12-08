#include "boot_sound.h"
extern "C" esp_err_t boot_sound_play(const char *path) {
    (void)path;
    return ESP_ERR_NOT_SUPPORTED;
}