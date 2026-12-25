// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "tools.brush.hpp"

auto PIXELS::TOOLS::BRUSH::seat(Point at, Whole size) -> PICTURE::Cell {
  const Float half = Float(size - 1) / 2.0f;
  return {Integer(std::floor(at.x - half)), Integer(std::floor(at.y - half))};
}
