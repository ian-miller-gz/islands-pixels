// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.flood.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Whole LAST = SIDE - 1;

auto filled(Row seeds, Row open) -> Row {
  seeds &= open;
  if (seeds == 0) return 0;
  Row run = seeds | (open & ((open + seeds) ^ open));
  for (Whole step = 1; step < SIDE; step *= 2) {
    run |= open & run >> step;
    open &= open >> step;
  }
  return run;
}

auto beside(Row row, Flag corners) -> Row {
  return corners ? row | row << 1 | row >> 1 : row;
}

}  // namespace

auto PIXELS::PICTURE::FLOOD::grown(
  const Rows &seeds, const Rows &open, Flag corners) -> Rows {
  Rows made{}, before{};
  for (Whole y = 0; y < SIDE; ++y) made[y] = ::filled(seeds[y], open[y]);
  while (made != before) {
    before = made;
    for (Whole y = 1; y < SIDE; ++y)
      made[y] |= ::filled(::beside(made[y - 1], corners), open[y]);
    for (Whole y = ::LAST; y > 0; --y)
      made[y - 1] |= ::filled(::beside(made[y], corners), open[y - 1]);
  }
  return made;
}

auto PIXELS::PICTURE::FLOOD::halo(const Rows &rows, Flag corners) -> Halo {
  Halo halo{};
  halo[NORTH][::LAST] = ::beside(rows[0], corners);
  halo[SOUTH][0] = ::beside(rows[::LAST], corners);
  for (Whole y = 0; y < SIDE; ++y) {
    const Row above = corners && y > 0 ? rows[y - 1] : 0;
    const Row under = corners && y < ::LAST ? rows[y + 1] : 0;
    const Row near = rows[y] | above | under;
    halo[EAST][y] = near >> ::LAST;
    halo[WEST][y] = near << ::LAST;
  }
  if (!corners) return halo;
  halo[NORTHWEST][::LAST] = rows[0] << ::LAST;
  halo[NORTHEAST][::LAST] = rows[0] >> ::LAST;
  halo[SOUTHWEST][0] = rows[::LAST] << ::LAST;
  halo[SOUTHEAST][0] = rows[::LAST] >> ::LAST;
  return halo;
}
