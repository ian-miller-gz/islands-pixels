// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.recent.hpp"

#include <algorithm>
#include <filesystem>
#include <format>

#include "session.values.held.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;

Vector<String> paths;
RECENT::Owed owed;

auto key(Whole place) -> String { return std::format("recent.{}", place); }

auto listed(const Lines &lines) -> Vector<String> {
  Vector<String> found;
  for (Whole place = 0; place < RECENT::MOST; ++place)
    if (const String *path = value(lines, ::key(place));
        path != nullptr && !path->empty())
      found.push_back(*path);
  return RECENT::joined(found, {});
}

}  // namespace

void PIXELS::SESSION::RECENT::read(const Lines &lines) {
  ::paths = ::listed(lines);
  ::owed = {};
}

void PIXELS::SESSION::RECENT::visit(const String &path) {
  const String whole =
    std::filesystem::absolute(path).lexically_normal().string();
  if (!VALUES::lasting(whole)) return;
  ::paths = with(::paths, whole);
  ::owed.visited = with(::owed.visited, whole);
  std::erase(::owed.dropped, whole);
}

void PIXELS::SESSION::RECENT::drop(const String &path) {
  if (std::erase(::paths, path) == 0) return;
  std::erase(::owed.visited, path);
  ::owed.dropped.push_back(path);
}

void PIXELS::SESSION::RECENT::clear() {
  for (const String &path : Vector<String>(::paths)) drop(path);
}

void PIXELS::SESSION::RECENT::lay(Lines &lines, const Owed &owed) {
  Vector<String> disk = ::listed(lines);
  std::erase_if(disk, [&](const String &path) {
    return std::ranges::contains(owed.dropped, path);
  });
  Lines ours;
  for (const String &path : joined(owed.visited, disk))
    ours.rows.emplace_back(::key(ours.rows.size()), path);
  Vector<String> keys;
  for (Whole place = 0; place < MOST; ++place) keys.push_back(::key(place));
  lines = merged(lines, ours, keys);
}

void PIXELS::SESSION::RECENT::settle(const Lines &lines, const Owed &owed) {
  if (::owed == owed) read(lines);
}

auto PIXELS::SESSION::RECENT::GET::paths() -> const Vector<String> & {
  return ::paths;
}

auto PIXELS::SESSION::RECENT::GET::owed() -> const Owed & { return ::owed; }
