// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/platform/selection.hpp>

#include "disk.system.hpp"

#if SR_PLATFORM != SR_WINDOWS
#include <cstdio>
#include <filesystem>

#include <sys/file.h>
#include <unistd.h>

namespace {
using namespace PIXELS::DISK;

auto told(int result) -> Answer {
  return result == 0 ? DONE : SYSTEM::answered(UNWRITABLE);
}

}  // namespace

auto PIXELS::DISK::SYSTEM::lock(Handle handle, Flag shared) -> Answer {
  return ::told(::flock(handle, (shared ? LOCK_SH : LOCK_EX) | LOCK_NB));
}

auto PIXELS::DISK::SYSTEM::cut(Handle handle, Whole size) -> Answer {
  if (failing() == WRITE) return UNWRITABLE;
  return ::told(::ftruncate(handle, off_t(size)));
}

auto PIXELS::DISK::SYSTEM::sync(Handle handle) -> Answer {
  if (failing() == SYNC) return BROKEN;
  return ::told(::fsync(handle));
}

void PIXELS::DISK::SYSTEM::settle(const String &path) {
  const String folder = std::filesystem::path(path).parent_path().string();
  Handle handle = SHUT;
  if (open(folder.empty() ? "." : folder, READING, handle) == DONE)
    static_cast<void>(::fsync(handle));
  close(handle);
}

auto PIXELS::DISK::SYSTEM::rename(const String &from, const String &to)
  -> Answer {
  return ::told(std::rename(from.c_str(), to.c_str()));
}

auto PIXELS::DISK::SYSTEM::spelled(const String &path) -> String {
  return path;
}

auto PIXELS::DISK::SYSTEM::allowed(const String &folder) -> Flag {
  return ::access(folder.c_str(), W_OK | X_OK) == 0;
}
#endif
