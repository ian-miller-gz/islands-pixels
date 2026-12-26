// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <system_error>

#include "disk.system.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::DISK;
using Path = std::filesystem::path;
using Folder = std::filesystem::directory_iterator;

struct Meaning {
  std::errc error;
  Answer answer;
};
constexpr Meaning MEANINGS[] = {
  {std::errc::no_such_file_or_directory, ABSENT},
  {std::errc::not_a_directory, ABSENT},
  {std::errc::no_space_on_device, FULL},
  {std::errc::file_too_large, FULL},
  {std::errc::text_file_busy, HELD},
  {std::errc::device_or_resource_busy, HELD},
  {std::errc::permission_denied, UNWRITABLE},
  {std::errc::operation_not_permitted, UNWRITABLE},
  {std::errc::is_a_directory, UNWRITABLE},
  {std::errc::read_only_file_system, UNWRITABLE}};

auto told(const std::error_code &refusal) -> Answer {
  if (!refusal) return DONE;
  for (const Meaning &meaning : MEANINGS)
    if (refusal == meaning.error) return meaning.answer;
  return BROKEN;
}

}  // namespace

auto PIXELS::DISK::followed(const String &path) -> String {
  std::error_code refusal;
  if (!std::filesystem::is_symlink(path, refusal)) return SYSTEM::spelled(path);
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
         SYSTEM::allowed(nearest.string());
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
  return SYSTEM::rename(from, to);
}

auto PIXELS::DISK::remove(const String &path) -> Answer {
  std::error_code refusal;
  const Flag gone = std::filesystem::remove(path, refusal);
  if (refusal) return ::told(refusal);
  return gone ? DONE : ABSENT;
}
