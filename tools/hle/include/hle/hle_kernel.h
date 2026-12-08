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
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void hle_kernel_init(void);
void hle_kernel_shutdown(void);
void hle_set_button_mask(unsigned char mask);
void hle_set_storage_path(const char *path);
void hle_set_assets_path(const char *path);
const char *hle_get_storage_path(void);
const char *hle_get_assets_path(void);

#ifdef __cplusplus
}
#endif
