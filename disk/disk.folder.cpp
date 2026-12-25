// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cerrno>
#include <filesystem>
#include <system_error>

#include <unistd.h>

#include "disk.system.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::DISK;
using Path = std::filesystem::path;
using Folder = std::filesystem::directory_iterator;

auto told(const std::error_code &refusal) -> Answer {
  if (!refusal) return DONE;
  errno = refusal.value();
  return SYSTEM::answered(UNWRITABLE);
}

}  // namespace

auto PIXELS::DISK::followed(const String &path) -> String {
  std::error_code refusal;
  if (!std::filesystem::is_symlink(path, refusal)) return path;
  const Path own = std::filesystem::weakly_canonical(path, refusal);
  return refusal ? path : own.string();
}

auto PIXELS::DISK::writable(const String &folder) -> Flag {
  std::error_code refusal;
  Path nearest = std::filesystem::absolute(folder, refusal);
  while (!std::filesystem::exists(nearest, refusal)) {
    if (nearest == nearest.parent_path()) return false;
    nearest = nearest.parent_path();
  }
  return std::filesystem::is_directory(nearest, refusal) &&
         ::access(nearest.c_str(), W_OK | X_OK) == 0;
}

auto PIXELS::DISK::ready(const String &folder) -> Answer {
  if (folder.empty()) return ABSENT;
  std::error_code refusal;
  std::filesystem::create_directories(folder, refusal);
  return ::told(refusal);
}

auto PIXELS::DISK::list(const String &folder, const String &ending)
  -> Vector<String> {
  Vector<String> names;
  std::error_code refusal;
  for (Folder at(folder, refusal); !refusal && at != Folder();
       at.increment(refusal)) {
    const String name = at->path().filename().string();
    if (name.ends_with(ending)) names.push_back(name);
  }
  std::ranges::sort(names);
  return names;
}

auto PIXELS::DISK::rename(const String &from, const String &to) -> Answer {
  if (failing() == WRITE) return UNWRITABLE;
  std::error_code refusal;
  std::filesystem::rename(from, to, refusal);
  return ::told(refusal);
}

auto PIXELS::DISK::remove(const String &path) -> Answer {
  std::error_code refusal;
  const Flag gone = std::filesystem::remove(path, refusal);
  if (refusal) return ::told(refusal);
  return gone ? DONE : ABSENT;
}
