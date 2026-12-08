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

import ctypes
import os

_dll_path = os.environ.get("HIGHBOY_ASSETS_LZ4_DLL", "liblz4.dll")
if hasattr(os, "add_dll_directory"):
    _dll_directory = os.add_dll_directory(os.path.dirname(os.path.abspath(_dll_path)))

_library = ctypes.CDLL(_dll_path)
_library.LZ4_compressBound.argtypes = [ctypes.c_int]
_library.LZ4_compressBound.restype = ctypes.c_int
_library.LZ4_compress_default.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_int, ctypes.c_int]
_library.LZ4_compress_default.restype = ctypes.c_int


def compress(source, mode="default", compression=0, store_size=True, return_bytearray=False):
    data = bytes(source)
    source_size = len(data)
    if source_size > 2147483647:
        raise ValueError("LZ4 input exceeds the block API limit")
    capacity = _library.LZ4_compressBound(source_size)
    if capacity <= 0:
        raise ValueError("LZ4 could not calculate an output bound")
    source_buffer = ctypes.create_string_buffer(data, max(source_size, 1))
    output_buffer = ctypes.create_string_buffer(capacity)
    output_size = _library.LZ4_compress_default(source_buffer, output_buffer, source_size, capacity)
    if output_size <= 0:
        raise RuntimeError("LZ4 compression failed")
    result = output_buffer.raw[:output_size]
    if store_size:
        result = source_size.to_bytes(4, "little") + result
    return bytearray(result) if return_bytearray else result
