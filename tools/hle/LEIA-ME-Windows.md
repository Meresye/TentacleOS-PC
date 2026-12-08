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

# TentacleOS PC Preview (HLE)

Extract the complete ZIP before launching `TentacleOS-PC-Preview.exe`. Keep the
`assets` folder beside the executable; it contains the original firmware icons,
frames, fonts and images used by the preview.

This package runs the original TentacleOS P4 firmware boot flow and LVGL interface
inside the repository's host HLE simulator. The screens, menus, settings and
navigation are compiled from the firmware source; this is a PC renderer for
previewing the interface, not a redesign or a web mock.

## Controls

- Arrow keys or WASD: move through the firmware UI
- Enter or Space: select
- Backspace or Escape: back
- Ctrl+Q: close

## Preview limitations

This executable runs on a PC without the physical High Boy device. Wi-Fi,
Bluetooth, NFC, Sub-GHz, LoRa, USB, sensors, LEDs, audio, SD hardware, flashing,
and other device operations do not run. The HLE layer supplies host-side stubs,
mock storage and unsupported/simulated responses. Screens and settings can be
viewed and navigated, but displayed results do not represent live hardware.

Do not use this package to flash a device. It is a desktop preview of the firmware
interface, and hardware-dependent actions are intentionally unavailable.

The full corresponding source is included under Source/TentacleOS-main.
It is distributed under the GNU General Public License, version 3 or later.
