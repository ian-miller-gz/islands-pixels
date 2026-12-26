// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/platform/selection.hpp>

#if SR_PLATFORM == SR_WINDOWS
#include <filesystem>

#include "disk.system.hpp"
#include "disk.win32.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::DISK;

constexpr DWORD BEYOND = 0x40000000;

auto told(BOOL done) -> Answer {
  return done ? DONE : SYSTEM::answered(UNWRITABLE);
}

}  // namespace

auto PIXELS::DISK::SYSTEM::lock(Handle handle, Flag shared) -> Answer {
  OVERLAPPED place = {};
  place.OffsetHigh = ::BEYOND;
  const DWORD kind = shared ? 0 : LOCKFILE_EXCLUSIVE_LOCK;
  return ::told(
    ::LockFileEx(
      WINDOWS::native(handle), kind | LOCKFILE_FAIL_IMMEDIATELY, 0, 1, 0,
      &place));
}

auto PIXELS::DISK::SYSTEM::cut(Handle handle, Whole size) -> Answer {
  if (failing() == WRITE) return UNWRITABLE;
  FILE_END_OF_FILE_INFO end = {};
  end.EndOfFile.QuadPart = LONGLONG(size);
  return ::told(
    ::SetFileInformationByHandle(
      WINDOWS::native(handle), FileEndOfFileInfo, &end, sizeof(end)));
}

auto PIXELS::DISK::SYSTEM::sync(Handle handle) -> Answer {
  if (failing() == SYNC) return BROKEN;
  return ::told(::FlushFileBuffers(WINDOWS::native(handle)));
}

void PIXELS::DISK::SYSTEM::settle(const String &) {}

auto PIXELS::DISK::SYSTEM::spelled(const String &path) -> String {
  std::error_code refusal;
  const auto own = std::filesystem::weakly_canonical(path, refusal);
  return refusal ? path : own.string();
}

auto PIXELS::DISK::SYSTEM::allowed(const String &folder) -> Flag {
  const HANDLE entered = WINDOWS::entered(folder, FILE_ADD_FILE);
  if (entered == INVALID_HANDLE_VALUE) return false;
  ::CloseHandle(entered);
  return true;
}
#endif
