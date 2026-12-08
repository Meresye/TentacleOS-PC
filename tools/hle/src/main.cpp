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
#include <cstdio>
#include <cstdlib>
#include <string>
#include <thread>
#include <chrono>
#include <filesystem>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

extern "C" {
#include "esp_log.h"
}
#include "hle/sdl_renderer.h"
#include "hle/hle_display.h"
#include "hle/spi_bridge_channel.h"
#include "hle/hle_kernel.h"
#include "lvgl_glue.h"
#include "input_manager.h"

#include <lvgl.h>

static const char *TAG = "MAIN";

static uint32_t lv_get_tick(void) {
    static const auto s_start = std::chrono::steady_clock::now();
    const auto now = std::chrono::steady_clock::now();
    return (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(now - s_start).count();
}

static std::filesystem::path get_executable_path(int argc, char **argv) {
#ifdef _WIN32
    std::wstring buffer(32768, L'\0');
    const DWORD length = GetModuleFileNameW(nullptr, buffer.data(),
                                            static_cast<DWORD>(buffer.size()));
    if (length > 0 && length < buffer.size()) {
        buffer.resize(length);
        return std::filesystem::path(buffer);
    }
#endif
    if (argc > 0 && argv != nullptr && argv[0] != nullptr) {
        std::error_code error;
        auto path = std::filesystem::absolute(argv[0], error);
        if (!error) {
            return path;
        }
    }
    return {};
}

int main(int argc, char **argv) {
    const auto executable_path = get_executable_path(argc, argv);
    if (executable_path.empty()) {
        ESP_LOGE(TAG, "Could not resolve the preview executable path");
        return 2;
    }
    const auto assets_path = executable_path.parent_path() / "assets";
    std::error_code path_error;
    if (!std::filesystem::is_directory(assets_path, path_error) || path_error) {
        ESP_LOGE(TAG, "Firmware assets folder is missing beside the executable: %s",
                 assets_path.string().c_str());
        return 2;
    }
    hle_set_assets_path(assets_path.string().c_str());
    ESP_LOGI(TAG, "Firmware assets loaded from %s", hle_get_assets_path());
    (void)argc; (void)argv;

    const char *snapshot_path = std::getenv("HLE_SNAPSHOT_PATH");
    const char *snapshot_ms_env = std::getenv("HLE_SNAPSHOT_MS");
    const uint32_t snapshot_ms =
        snapshot_ms_env ? static_cast<uint32_t>(std::strtoul(snapshot_ms_env, nullptr, 10)) : 0;
    bool snapshot_taken = false;
    const char *storage_path = std::getenv("HLE_STORAGE_PATH");
    if (storage_path != nullptr && storage_path[0] != '\0') {
        hle_set_storage_path(storage_path);
    }
    int exit_code = 0;

    hle::SDLRenderer renderer;
    if (!renderer.init()) {
        fprintf(stderr, "Failed to initialize SDL2\n");
        return 1;
    }

    lv_init();
    lv_tick_set_cb(lv_get_tick);

    // Create bridge channel and hand it to kernel + shims
    hle::SPIBridgeChannel channel;
    hle_set_bridge_channel(&channel);

    // Boot firmware
    hle_kernel_init();

    ESP_LOGI(TAG, "=== TentacleOS HLE running ===");

    bool quit = false;
    while (!quit) {
        uint8_t keys_held;
        renderer.handle_events(keys_held, quit);
        hle_set_button_mask(keys_held);
        input_manager_hle_poll();
        if (lvgl_glue_is_ready() && lvgl_glue_lock(5)) {
            lv_timer_handler();
            lvgl_glue_unlock();
        }
        renderer.render();
        if (!snapshot_taken && snapshot_path != nullptr && lv_get_tick() >= snapshot_ms) {
            if (!hle::Display::instance().save_ppm(snapshot_path)) {
                ESP_LOGE(TAG, "Failed to save snapshot to %s", snapshot_path);
                exit_code = 1;
            }
            snapshot_taken = true;
            quit = true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 fps
    }
    hle_kernel_shutdown();

    renderer.shutdown();
    ESP_LOGI(TAG, "Shutdown complete");
    return exit_code;
}
