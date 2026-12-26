// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <string>

#include <windows.h>

#include "disk.handle.hpp"

namespace PIXELS::DISK::WINDOWS {

constexpr DWORD SHARED = FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE;

auto wide(const String &path) -> std::wstring;

auto native(Handle handle) -> HANDLE;

auto entered(const String &path, DWORD access) -> HANDLE;

}  // namespace PIXELS::DISK::WINDOWS
