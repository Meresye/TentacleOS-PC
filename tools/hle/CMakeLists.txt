# Copyright (c) 2025 HIGH CODE LLC
#
# TentacleOS is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# TentacleOS is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with TentacleOS. If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 3.16)
project(TentacleOS_HLE C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(FIRMWARE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set(HLE_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(HLE_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(HLE_ASSETS_DIR "${FIRMWARE_ROOT}/firmware_p4/temp")
file(STRINGS "${FIRMWARE_ROOT}/common/metadata/version_info.txt" FW_VERSION LIMIT_COUNT 1)
string(STRIP "${FW_VERSION}" FW_VERSION)
set(HLE_VERSION_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${HLE_VERSION_GENERATED_DIR}")
configure_file("${FIRMWARE_ROOT}/common/metadata/ota_version.h.in" "${HLE_VERSION_GENERATED_DIR}/ota_version.h" @ONLY)

# ── Collect firmware component include dirs ───────────────────────────────────
function(collect_firmware_includes TARGET_DIR OUTPUT_VAR)
    set(_includes "")
    file(GLOB_RECURSE _dirs CONFIGURE_DEPENDS LIST_DIRECTORIES true
        "${TARGET_DIR}/components/*/include")
    foreach(_dir ${_dirs})
        list(APPEND _includes ${_dir})
    endforeach()
    set(${OUTPUT_VAR} ${_includes} PARENT_SCOPE)
endfunction()
collect_firmware_includes("${FIRMWARE_ROOT}/firmware_c5" C5_INCLUDES)
collect_firmware_includes("${FIRMWARE_ROOT}/firmware_p4" P4_INCLUDES)

function(collect_firmware_sources TARGET_DIR PATTERN OUTPUT_VAR)
    file(GLOB_RECURSE _sources CONFIGURE_DEPENDS "${TARGET_DIR}/${PATTERN}")
    set(${OUTPUT_VAR} ${_sources} PARENT_SCOPE)
endfunction()

# ── C5 firmware sources ──────────────────────────────────────────────────────
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_c5" "components/Core/*.c" C5_CORE_SRC)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_c5" "main/*.c" C5_MAIN_SRC)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_c5" "components/Drivers/*.c" C5_DRV)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_c5" "components/Service/*.c" C5_SVC)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_c5" "components/Drivers/*/*.c" C5_DRV_DEEP)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_c5" "components/Service/*/*.c" C5_SVC_DEEP)

# ── P4 firmware sources ──────────────────────────────────────────────────────
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_p4" "components/Core/*.c" P4_CORE_SRC)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_p4" "main/*.c" P4_MAIN_SRC)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_p4" "components/Drivers/*.c" P4_DRV)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_p4" "components/Drivers/*/*.c" P4_DRV_DEEP)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_p4" "components/Service/*.c" P4_SVC)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_p4" "components/Service/*/*.c" P4_SVC_DEEP)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_p4" "components/Applications/*.c" P4_APP)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_p4" "components/Applications/*/*.c" P4_APP_DEEP)
collect_firmware_sources("${FIRMWARE_ROOT}/firmware_p4" "components/Applications/*/*/*.c" P4_APP_DEEP2)

# ── Dependencies ─────────────────────────────────────────────────────────────
option(HLE_BUILD_TESTS "Build the HLE regression tests" ON)
include(FetchContent)

file(GLOB_RECURSE HLE_ASSET_SOURCES CONFIGURE_DEPENDS "${FIRMWARE_ROOT}/firmware_p4/assets/*")
set(HLE_ASSETS_STAMP "${HLE_ASSETS_DIR}/.hle_assets_stamp")
if(WIN32)
    set(HLE_ASSET_CONVERTER_COMMAND powershell -NoProfile -ExecutionPolicy Bypass -File "${FIRMWARE_ROOT}/tools/png_to_bin/png_conversor_to_bin.ps1")
else()
    set(HLE_ASSET_CONVERTER_COMMAND bash "${FIRMWARE_ROOT}/tools/png_to_bin/png_conversor_to_bin.sh")
endif()
add_custom_command(
    OUTPUT ${HLE_ASSETS_STAMP}
    COMMAND ${HLE_ASSET_CONVERTER_COMMAND}
    COMMAND ${CMAKE_COMMAND} -E touch ${HLE_ASSETS_STAMP}
    WORKING_DIRECTORY "${FIRMWARE_ROOT}/firmware_p4"
    DEPENDS ${HLE_ASSET_SOURCES} "${FIRMWARE_ROOT}/tools/png_to_bin/png_conversor_to_bin.sh" "${FIRMWARE_ROOT}/tools/png_to_bin/png_conversor_to_bin.ps1"
    COMMENT "Generating HLE LVGL assets"
)
add_custom_target(hle_assets DEPENDS ${HLE_ASSETS_STAMP})

# cJSON
set(ENABLE_CJSON_TEST OFF CACHE BOOL "Build cJSON tests" FORCE)
set(ENABLE_CJSON_UNINSTALL OFF CACHE BOOL "Create cJSON uninstall target" FORCE)
set(ENABLE_TARGET_EXPORT OFF CACHE BOOL "Export cJSON CMake targets" FORCE)
set(CJSON_OVERRIDE_BUILD_SHARED_LIBS ON CACHE BOOL "Override cJSON library type" FORCE)
set(CJSON_BUILD_SHARED_LIBS OFF CACHE BOOL "Build cJSON as a shared library" FORCE)
FetchContent_Declare(cjson GIT_REPOSITORY https://github.com/DaveGamble/cJSON.git GIT_TAG c859b25da02955fef659d658b8f324b5cde87be3) # v1.7.19
# cJSON 1.7.19 still declares a 3.0 minimum, predating CMake 4's removal of pre-3.5 compatibility.
set(_hle_saved_policy_minimum "${CMAKE_POLICY_VERSION_MINIMUM}")
if(NOT DEFINED CMAKE_POLICY_VERSION_MINIMUM OR CMAKE_POLICY_VERSION_MINIMUM VERSION_LESS 3.5)
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
endif()
FetchContent_MakeAvailable(cjson)
if(_hle_saved_policy_minimum STREQUAL "")
    unset(CMAKE_POLICY_VERSION_MINIMUM)
else()
    set(CMAKE_POLICY_VERSION_MINIMUM "${_hle_saved_policy_minimum}")
endif()
unset(_hle_saved_policy_minimum)

if(HLE_BUILD_TESTS)
FetchContent_Declare(googletest GIT_REPOSITORY https://github.com/google/googletest.git GIT_TAG v1.14.0)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
endif()

set(LV_BUILD_CONF_DIR "${HLE_INCLUDE_DIR}" CACHE PATH "Directory containing the HLE lv_conf.h" FORCE)
set(CONFIG_LV_BUILD_DEMOS OFF CACHE BOOL "Build LVGL demos" FORCE)
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE BOOL "Build LVGL examples" FORCE)
set(CONFIG_LV_USE_THORVG_INTERNAL OFF CACHE BOOL "Build LVGL's internal ThorVG" FORCE)
FetchContent_Declare(lvgl GIT_REPOSITORY https://github.com/lvgl/lvgl.git GIT_TAG v9.4.0)
FetchContent_MakeAvailable(lvgl)

option(HLE_BUILD_INTERACTIVE "Build the SDL2 High Boy simulator" ON)
if(HLE_BUILD_INTERACTIVE)
    find_package(SDL2 REQUIRED)
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()
add_compile_definitions(HLE_BUILD)
add_compile_options(-Wall -Wextra -Wno-unused-parameter -Wno-unused-variable
    -Wno-sign-compare -Wno-missing-field-initializers -fno-strict-aliasing)
set(HLE_FS_WRAP_OPTIONS
    -Wl,--wrap=fopen
    -Wl,--wrap=stat
    -Wl,--wrap=opendir
    -Wl,--wrap=mkdir
    -Wl,--wrap=access
    -Wl,--wrap=remove
    -Wl,--wrap=rename
    -Wl,--wrap=unlink
)

# ── Libraries ────────────────────────────────────────────────────────────────
file(GLOB_RECURSE HLE_SRC CONFIGURE_DEPENDS "${HLE_SRC_DIR}/*.cpp")
list(FILTER HLE_SRC EXCLUDE REGEX ".*main\\.cpp$")
list(FILTER HLE_SRC EXCLUDE REGEX ".*hle_stub_ui_wifi\\.cpp$")        # main is for interactive only
list(FILTER HLE_SRC EXCLUDE REGEX ".*lv_port.*\\.cpp$")   # lv_port needs display context
list(FILTER HLE_SRC EXCLUDE REGEX ".*hle_kernel.*\\.cpp$") # kernel needs LVGL + bridge
add_library(hle_shims STATIC ${HLE_SRC})
target_include_directories(hle_shims PUBLIC ${HLE_INCLUDE_DIR} ${P4_INCLUDES})
target_include_directories(hle_shims PUBLIC ${lvgl_SOURCE_DIR}/src)
target_compile_options(hle_shims PRIVATE -Wno-pmf-conversions)
target_compile_definitions(hle_shims PRIVATE HLE_ASSETS_DIR="${HLE_ASSETS_DIR}")

# The C5 is a hardware coprocessor. HLE simulates its SPI responses in
# hle_kernel.cpp; its physical drivers are intentionally not built for PC.
add_library(firmware_c5 INTERFACE)

add_library(firmware_p4 STATIC
    ${P4_CORE_SRC} ${P4_MAIN_SRC}
    ${P4_DRV} ${P4_DRV_DEEP} ${P4_SVC} ${P4_SVC_DEEP}
    ${P4_APP} ${P4_APP_DEEP} ${P4_APP_DEEP2}
)
target_include_directories(firmware_p4 SYSTEM PRIVATE ${HLE_INCLUDE_DIR} ${P4_INCLUDES} ${HLE_VERSION_GENERATED_DIR})
target_include_directories(firmware_p4 SYSTEM PRIVATE ${cjson_SOURCE_DIR} ${lvgl_SOURCE_DIR}/src)
target_compile_options(firmware_p4 PRIVATE -Wno-implicit-function-declaration -include "${HLE_INCLUDE_DIR}/esp_attr.h")
target_compile_definitions(firmware_p4 PRIVATE ESP_PLATFORM ENABLE_SOUND=1 MINIGB_APU_AUDIO_FORMAT_S16SYS MP3_AUDIO_DECODE=0)
target_link_libraries(firmware_p4 PUBLIC lvgl)

# P4: exclude hardware drivers and transports that need deep external stacks
get_target_property(_p4_srcs firmware_p4 SOURCES)
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Service/wardrive/wardrive\\.c$") # UART/GPS wardrive hardware backend is unavailable in PC preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Service/power_manager/power_manager_usb\\.c$") # TinyUSB bus callbacks are unavailable in PC preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Service/lvgl/lvgl_glue\\.c$") # HLE supplies SDL-backed LVGL lifecycle and orientation.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Service/lvgl/lvgl_screen_share\\.c$") # Physical SPI screen sharing is unavailable in PC preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Service/muse/hb_muse_p4_service\\.c$") # Audio/bridge-backed Muse actions are unavailable in PC preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Service/boot_sound/boot_sound\\.c$") # Audio playback is disabled in the PC preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Drivers/qmi8658a/.*\\.c$") # IMU hardware driver is unavailable in PC preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Drivers/st25r3916/.*\\.c$") # NFC reader hardware driver is unavailable in PC preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Drivers/st7789/.*\\.c$") # Physical LCD driver; HLE uses SDL rendering.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Drivers/sx1262/.*\\.c$") # LoRa radio hardware is unavailable in PC preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Drivers/audio_i2s/audio_i2s\.c$") # Audio output and microphone are unavailable in PC preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*spi_bridge_phy.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*c5_flasher.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*bad_usb.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*LoRa/.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Service/host_link/.*\\.c$")
# Keep the WiFi application backends excluded; compile the firmware UI screens for preview.
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Applications/wifi/.*\\.c$")


list(FILTER _p4_srcs EXCLUDE REGEX ".*tusb.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*ys_rfid2.*hal.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*/nfc/.*/nfc_crypto\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*/nfc/.*/mf_desfire\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*/nfc/.*/mf_ultralight\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*/nfc/.*/t2t_emu\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*storage_vfs/vfs_sdcard.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*/Service/storage_vfs/usb_msc\\.c$") # USB MSC requires physical TinyUSB.
list(FILTER _p4_srcs EXCLUDE REGEX ".*storage_vfs/vfs_spiffs.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*storage_vfs/vfs_littlefs.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*storage_vfs/vfs_ramfs.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*console/.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*ota/.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*sd_card/.*\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*lv_port_disp\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*lv_port_indev\\.c$")
list(FILTER _p4_srcs EXCLUDE REGEX ".*lv_port_touch\\.c$")
set_target_properties(firmware_p4 PROPERTIES SOURCES "${_p4_srcs}")

# ── Tests ────────────────────────────────────────────────────────────────────
if(HLE_BUILD_TESTS)
enable_testing()
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")
add_executable(hle_tests ${TEST_SOURCES})
target_link_libraries(hle_tests PRIVATE hle_shims GTest::gtest_main pthread)
target_include_directories(hle_tests PRIVATE ${HLE_INCLUDE_DIR})
target_link_options(hle_tests PRIVATE ${HLE_FS_WRAP_OPTIONS})
include(GoogleTest)
gtest_discover_tests(hle_tests)
endif()

# ── Interactive ──────────────────────────────────────────────────────────────
if(HLE_BUILD_INTERACTIVE)
    set(INTERACTIVE_SRC
        "${HLE_SRC_DIR}/main.cpp"
        "${HLE_SRC_DIR}/hal/lv_port_disp_hle.cpp"
        "${HLE_SRC_DIR}/hal/lv_port_indev_hle.cpp"
        "${HLE_SRC_DIR}/hal/hle_kernel.cpp"
        "${HLE_SRC_DIR}/hal/hle_stub_system.cpp"
        "${HLE_SRC_DIR}/hal/hle_stub_unavailable.c"

        "${HLE_SRC_DIR}/hal/hle_stub_dispatchers.cpp"
    )
    add_executable(hle_interactive ${INTERACTIVE_SRC})
    if(WIN32)
        set_target_properties(hle_interactive PROPERTIES OUTPUT_NAME "TentacleOS-PC-Preview")
    endif()
    target_include_directories(hle_interactive PRIVATE ${HLE_INCLUDE_DIR} ${HLE_VERSION_GENERATED_DIR})
    target_include_directories(hle_interactive SYSTEM PRIVATE ${P4_INCLUDES} ${lvgl_SOURCE_DIR} ${lvgl_SOURCE_DIR}/src)
    target_compile_definitions(hle_interactive PRIVATE HLE_ASSETS_DIR="${HLE_ASSETS_DIR}" SDL_MAIN_HANDLED)
    if(WIN32)
        target_link_options(hle_interactive PRIVATE -mconsole)
    endif()
    target_link_options(hle_interactive PRIVATE ${HLE_FS_WRAP_OPTIONS})
    target_link_libraries(hle_interactive PRIVATE "-Wl,--start-group" firmware_p4 hle_shims "-Wl,--end-group" firmware_c5 lvgl SDL2::SDL2 pthread cjson)
    add_dependencies(hle_interactive hle_assets)
    message(STATUS "SDL2 found — hle_interactive enabled")
endif()
