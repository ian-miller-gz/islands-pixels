// SPDX-License-Identifier: AGPL-3.0-or-later
#include <limits>

#include "convert.quantize.grid.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT::QUANTIZE;
using namespace PIXELS::PALETTE::OKLAB;

constexpr Whole FEW = 48;

void tried(
  const Lab &lab, Word place, const Labs &labs, Lane &least, Places &found) {
  for (Whole lane = 0; lane < LANES; ++lane) {
    const Float apart =
      PALETTE::OKLAB::apart(lab, {labs.l[lane], labs.a[lane], labs.b[lane]});
    const Flag nearer = apart < least[lane];
    found[lane] = nearer ? place : found[lane];
    least[lane] = nearer ? apart : least[lane];
  }
}

}  // namespace

auto PIXELS::CONVERT::QUANTIZE::nearest(Grid &grid, const Labs &labs)
  -> Places {
  Places found{};
  if (grid.labs.size() > ::FEW) {
    for (Whole lane = 0; lane < LANES; ++lane)
      found[lane] =
        Word(nearest(grid, Lab{labs.l[lane], labs.a[lane], labs.b[lane]}));
    return found;
  }
  Lane least;
  least.fill(std::numeric_limits<Float>::max());
  for (Whole at = 0; at < grid.labs.size(); ++at)
    ::tried(grid.labs[at], Word(at), labs, least, found);
  return found;
}
