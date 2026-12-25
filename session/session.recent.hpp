// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "session.lines.hpp"

namespace PIXELS::SESSION::RECENT {

constexpr Whole MOST = 10;

auto with(Vector<String> paths, const String &path) -> Vector<String>;

auto joined(const Vector<String> &ours, const Vector<String> &disk)
  -> Vector<String>;

auto shown(const Vector<String> &paths) -> Vector<String>;

struct Owed {
  Vector<String> visited, dropped;
  auto operator==(const Owed &) const -> Flag = default;
};

void read(const Lines &lines);

void visit(const String &path);

void drop(const String &path);

void clear();

void lay(Lines &lines, const Owed &owed);

void settle(const Lines &lines, const Owed &owed);

namespace GET {

auto paths() -> const Vector<String> &;

auto owed() -> const Owed &;

}  // namespace GET

}  // namespace PIXELS::SESSION::RECENT
