// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>
#include <iterator>
#include <tuple>

#include "tools.worn.hpp"

namespace {
using namespace PIXELS;
using PALETTE::Colour;
using TOOLS::WORN::Tally;
}  // namespace

auto PIXELS::TOOLS::WORN::done(const Work &work) -> Vector<PALETTE::Swatch> {
  Vector<Tally> worn;
  std::ranges::copy_if(work.table, std::back_inserter(worn), [](Tally tally) {
    return tally.colour != 0;
  });
  std::ranges::sort(worn, {}, [](const Tally &tally) {
    const auto [red, green, blue, alpha] = std::bit_cast<Colour>(tally.colour);
    return std::tuple(~tally.count, red, green, blue);
  });
  Vector<PALETTE::Swatch> swatches;
  for (const Tally &tally : worn)
    swatches.push_back(PALETTE::swatch(std::bit_cast<Colour>(tally.colour)));
  return swatches;
}
