// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.reduce.internal.hpp"

namespace {

auto middle(Whole at, Whole source, Whole made) -> Whole {
  return (2 * at + 1) * source / (2 * made);
}

}  // namespace

void PIXELS::CONVERT::REDUCE::picked(Work &work) {
  const auto &[w, h, pixels] = *work.source;
  auto &raster = work.made.raster;
  const Whole at = work.from + work.made.made++;
  const Whole row = ::middle(at, h, work.choice.sides.h) * w;
  for (Whole column = 0; column < raster.w; ++column)
    raster.pixels.push_back(
      edged(pixels[row + ::middle(column, w, raster.w)], work.choice.soft));
}
