<!--
Copyright (c) 2025 HIGH CODE LLC

TentacleOS is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

TentacleOS is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with TentacleOS. If not, see <https://www.gnu.org/licenses/>.
-->

# Host HLE compatibility

The HLE executable runs the firmware's original P4 boot flow and LVGL screens on a
desktop display. Its Windows and Linux builds use the same firmware UI source.


The Linux HLE target uses host-side ESP-IDF shims. It does not exercise physical
radios, microphones, DMA or flash, and its test results are not device validation.

## Windows PC preview

The Windows package script at tools/hle/package_windows.ps1 builds a portable
Windows x64 package from the original firmware UI sources. It includes converted
LVGL assets, runtime DLLs and the corresponding source tree. The preview has no
device radios, sensors, flash or display controller. HLE stubs make hardware
operations inert or return simulated/unsupported results.
## Protocol CRC

`tools/hle/include/esp_rom_crc.h` and `tools/hle/src/esp_rom_crc.cpp` supply only
the ROM function used by the paired SPI protocol: `esp_rom_crc16_le`. The shim
matches ESP-IDF's reflected CRC-16 polynomial (`0x8408`) and complements the
accumulator on entry and exit. Passing a returned value into the next call
therefore continues the CRC over the concatenated input. An empty input returns
the seed unchanged. This is not a stub that accepts arbitrary frames.

Reference semantics: ESP-IDF `components/esp_rom/include/esp_rom_crc.h` and
`components/esp_rom/linux/esp_rom_crc.c`, function `esp_rom_crc16_le`. Firmware
continues to use the real ESP-IDF header and implementation, without changes to
either production copy of `spi_protocol.h`.

`test_esp_rom_crc.cpp` checks the standard `123456789` vectors (X-25 check
`0x906e`, complemented KERMIT check `0xde76`), binary data, every empty-input
seed, split-buffer chaining, real SPI frame golden bytes and single-bit
corruption rejection. The binary and frame goldens were independently calculated
using bit reversal and the non-reflected CRC-CCITT implementation in Python's
`binascii.crc_hqx`.

## Headless regression suite

On Linux, with CMake, a C/C++ compiler, Git and network access for pinned test
dependencies:

```sh
cmake -S tools/hle -B build/hle -DHLE_BUILD_INTERACTIVE=OFF
cmake --build build/hle --target hle_tests --parallel 2
ctest --test-dir build/hle --output-on-failure
```

The headless suite does not require SDL2. The full HLE executable still requires
Linux's GNU-compatible linker wrapping for filesystem shims; macOS-only CRC
checks do not substitute for running the Linux suite. See the repository README
for the interactive simulator and its additional dependencies.

The pinned cJSON 1.7.19 (`c859b25da02955fef659d658b8f324b5cde87be3`) dependency uses a legacy CMake minimum. Its configure
step applies a policy floor of 3.5 for CMake 4 compatibility, then restores the
caller setting. Dependency sources and firmware builds are unchanged.
