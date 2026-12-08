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

#ifndef HLE_SYS_STAT_H
#define HLE_SYS_STAT_H

#include_next <sys/stat.h>

#ifdef _WIN32
#ifdef __cplusplus
extern "C" {
#endif
int hle_mkdir(const char *path, mode_t mode);
#ifdef __cplusplus
}
#endif
#define HLE_MKDIR_ONE(path) hle_mkdir(path, 0755)
#define HLE_MKDIR_TWO(path, mode) hle_mkdir(path, mode)
#define HLE_MKDIR_PICK(_1, _2, name, ...) name
#define mkdir(...) HLE_MKDIR_PICK(__VA_ARGS__, HLE_MKDIR_TWO, HLE_MKDIR_ONE, unused)(__VA_ARGS__)
#endif

#endif