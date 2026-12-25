// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include <sys/file.h>
#include <unistd.h>

#include "disk.system.hpp"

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
