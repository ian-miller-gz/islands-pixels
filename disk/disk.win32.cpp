// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/platform/selection.hpp>

#if SR_PLATFORM == SR_WINDOWS
#include <filesystem>

#include <io.h>

#include "disk.system.hpp"
#include "disk.win32.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::DISK;

struct Meaning {
  DWORD error;
  Answer answer;
};
constexpr Meaning MEANINGS[] = {
  {ERROR_FILE_NOT_FOUND, ABSENT},    {ERROR_PATH_NOT_FOUND, ABSENT},
  {ERROR_INVALID_NAME, ABSENT},      {ERROR_DIRECTORY, ABSENT},
  {ERROR_INVALID_DRIVE, ABSENT},     {ERROR_BAD_PATHNAME, ABSENT},
  {ERROR_DISK_FULL, FULL},           {ERROR_HANDLE_DISK_FULL, FULL},
  {ERROR_DISK_QUOTA_EXCEEDED, FULL}, {ERROR_FILE_TOO_LARGE, FULL},
  {ERROR_LOCK_VIOLATION, HELD},      {ERROR_SHARING_VIOLATION, HELD},
  {ERROR_WRITE_PROTECT, UNWRITABLE}};
constexpr DWORD DENIED[] = {
  ERROR_ACCESS_DENIED, ERROR_PRIVILEGE_NOT_HELD, ERROR_DELETE_PENDING};

}  // namespace

auto PIXELS::DISK::WINDOWS::wide(const String &path) -> std::wstring {
  return std::filesystem::path(path).wstring();
}

auto PIXELS::DISK::WINDOWS::native(Handle handle) -> HANDLE {
  return reinterpret_cast<HANDLE>(::_get_osfhandle(handle));
}

auto PIXELS::DISK::SYSTEM::answered(Answer refused) -> Answer {
  const DWORD error = ::GetLastError();
  for (const DWORD denied : ::DENIED)
    if (denied == error) return refused;
  for (const ::Meaning &meaning : ::MEANINGS)
    if (meaning.error == error) return meaning.answer;
  return BROKEN;
}

auto PIXELS::DISK::WINDOWS::entered(const String &path, DWORD access)
  -> HANDLE {
  return ::CreateFileW(
    wide(path).c_str(), access, SHARED, nullptr, OPEN_EXISTING,
    FILE_FLAG_BACKUP_SEMANTICS, nullptr);
}
#endif
