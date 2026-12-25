// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <cstdint>

#include "tools.gradient.hpp"

namespace PIXELS::TOOLS::GRADIENT {

using Level = std::uint16_t;

using Levels = std::array<Level, PICTURE::SIDE>;

using Exact = double;

struct Pull {
  PICTURE::Cell way;
  Integer square = 0, levels = 0;
  Exact scale = 0.0;
};

auto pulled(const Ramp &ramp) -> Pull;

auto less(PICTURE::Cell one, PICTURE::Cell other) -> PICTURE::Cell;

auto product(PICTURE::Cell one, PICTURE::Cell other) -> Integer;

auto rooted(const Pull &pull, Integer distance) -> Integer;

auto along(const Ramp &ramp, const Pull &pull, PICTURE::Cell from) -> Levels;

}  // namespace PIXELS::TOOLS::GRADIENT
