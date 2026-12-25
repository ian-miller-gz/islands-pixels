// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.turned.hpp"

#include <iterator>
#include <utility>

namespace {
using namespace PIXELS;

struct Turn {
  Flag crossed = false, across = false, down = false;
};

constexpr Turn TURNS[] = {
  {},
  {.across = true},
  {.across = true, .down = true},
  {.down = true},
  {.crossed = true},
  {.crossed = true, .down = true},
  {.crossed = true, .across = true, .down = true},
  {.crossed = true, .across = true}};

}  // namespace

auto PIXELS::CONVERT::turned(Raster raster, Whole turn) -> Raster {
  if (turn <= 1 || turn > std::size(::TURNS)) return raster;
  const auto [crossed, across, down] = ::TURNS[turn - 1];
  const auto &[w, h, pixels] = raster;
  Raster seen{crossed ? h : w, crossed ? w : h, {}};
  seen.pixels.reserve(pixels.size());
  for (Whole y = 0; y < seen.h; ++y)
    for (Whole x = 0; x < seen.w; ++x) {
      const Whole column = crossed ? y : x, row = crossed ? x : y;
      seen.pixels.push_back(
        pixels
          [(down ? h - 1 - row : row) * w +
           (across ? w - 1 - column : column)]);
    }
  return seen;
}
