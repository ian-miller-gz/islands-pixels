// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "session.recent.hpp"

namespace {
using namespace PIXELS;
using Path = std::filesystem::path;

constexpr Whole BRIEF = 2;

auto ended(const String &path, Whole names) -> String {
  Path rest = Path(path), end = rest.filename();
  for (Whole name = 1; name < names; ++name) {
    rest = rest.parent_path();
    end = rest.filename() / end;
  }
  return end.string();
}

auto alone(const Vector<String> &paths, const String &path, Whole names)
  -> Flag {
  const String end = ::ended(path, names);
  return std::ranges::none_of(paths, [&](const String &other) {
    return other != path && ::ended(other, names) == end;
  });
}

auto deep(const String &path) -> Whole {
  return Whole(std::ranges::distance(Path(path)));
}

}  // namespace

auto PIXELS::SESSION::RECENT::with(Vector<String> paths, const String &path)
  -> Vector<String> {
  return joined({path}, paths);
}

auto PIXELS::SESSION::RECENT::joined(
  const Vector<String> &ours, const Vector<String> &disk) -> Vector<String> {
  Vector<String> all;
  for (const Vector<String> *part : {&ours, &disk})
    for (const String &path : *part)
      if (all.size() < MOST && !std::ranges::contains(all, path))
        all.push_back(path);
  return all;
}

auto PIXELS::SESSION::RECENT::shown(const Vector<String> &paths)
  -> Vector<String> {
  Vector<String> names;
  for (const String &path : paths) {
    Whole parts = ::BRIEF;
    while (parts < ::deep(path) && !::alone(paths, path, parts)) ++parts;
    names.push_back(::ended(path, parts));
  }
  return names;
}
