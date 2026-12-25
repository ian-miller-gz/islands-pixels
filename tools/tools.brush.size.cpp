// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.brush.hpp"

auto PIXELS::TOOLS::BRUSH::larger(Whole size) -> Whole {
  if (size < FINE) return size + 1;
  return std::min((size / COARSE + 1) * COARSE, MOST);
}

auto PIXELS::TOOLS::BRUSH::smaller(Whole size) -> Whole {
  if (size <= FINE) return std::max<Whole>(size, 2) - 1;
  return (size - 1) / COARSE * COARSE;
}
