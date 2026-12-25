// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.pattern.hpp"

namespace PIXELS::TOOLS::GRADIENT {

constexpr Whole LEAST = 2, MOST = 16;
constexpr Whole SMOOTH = 256;

enum Form { LINEAR, RADIAL };

struct Ends {
  PICTURE::Cell from, to;
  auto operator==(const Ends &) const -> Flag = default;
};

struct Choice {
  Form form = LINEAR;
  PATTERN::Kind pattern = PATTERN::FOUR;
  Whole steps = LEAST;
  Flag region = false;
  auto operator==(const Choice &) const -> Flag = default;
};

struct Ramp {
  Ends ends;
  Choice choice;
  Vector<PICTURE::Colour> colours;
};

auto ramp(
  const Ends &ends, const Choice &choice, PICTURE::Colour first,
  PICTURE::Colour second) -> Ramp;

auto level(const Ramp &ramp, PICTURE::Cell cell) -> Whole;

auto tile(const Ramp &ramp, PICTURE::Cell corner) -> PICTURE::Tile;

}  // namespace PIXELS::TOOLS::GRADIENT
