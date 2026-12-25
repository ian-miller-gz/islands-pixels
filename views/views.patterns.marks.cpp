// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <format>

#include "views.marks.hpp"
#include "views.patterns.hpp"

namespace {
using namespace PIXELS;
using TOOLS::PATTERN::Kind;
using TOOLS::PATTERN::KINDS;

constexpr Whole SIDE = 16;
constexpr STRING::Hot SMOOTH = "##99887766554321";
constexpr STRING::Hot BANDS = "####777744441111";
constexpr Char INK = '#', CLEAR = '.';

constexpr Whole SHOWN[KINDS] = {1, 1, 1, 2, 4, 8, 8, 8};

struct Drawn {
  String name, art;
};

auto dotted(Kind kind) -> String {
  const PICTURE::Rows rows = TOOLS::PATTERN::rows(kind, ::SHOWN[kind]);
  String art;
  for (Whole place = 0; place < ::SIDE * ::SIDE; ++place) {
    const Whole x = place % ::SIDE / 2, y = place / ::SIDE / 2;
    art += (rows[y] >> x & 1) != 0 ? ::INK : ::CLEAR;
  }
  return art;
}

auto repeated(STRING::Hot row) -> String {
  String art;
  for (Whole y = 0; y < ::SIDE; ++y) art += row;
  return art;
}

auto art(Kind kind) -> String {
  if (kind == Kind::SMOOTH) return ::repeated(::SMOOTH);
  return kind == Kind::BANDS ? ::repeated(::BANDS) : ::dotted(kind);
}

auto filed() -> Flag {
  static std::array<Drawn, KINDS> kept;
  for (Whole kind = 0; kind < KINDS; ++kind) {
    kept[kind] = {std::format("pattern.{}", kind), ::art(Kind(kind))};
    VIEWS::MARKS::offer({kept[kind].name.c_str(), kept[kind].art.c_str()});
  }
  return true;
}

const Flag offered = ::filed();

}  // namespace
