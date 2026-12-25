// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::COMPOSITE {

struct Sum {
  Whole red = 0, green = 0, blue = 0, alpha = 0;
};

void add(
  Sum &sum, const PICTURE::Tile &tile, PICTURE::Cell corner,
  const PICTURE::Window &window);

auto mean(const Sum &sum, const PICTURE::Window &window) -> PICTURE::Colour;

}  // namespace PIXELS::COMPOSITE
