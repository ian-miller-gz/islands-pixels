// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "convert.quantize.match.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::QUANTIZE;
namespace LIGHT = PALETTE::LIGHT;
namespace OKLAB = PALETTE::OKLAB;

auto plain(const Choice &choice) -> Flag {
  return choice.strength == 0 || choice.dither == QUANTIZE::NONE ||
         (choice.dither == ORDERED && choice.ranks.rank.empty());
}

auto readied(const Choice &choice) -> Choice {
  if (::plain(choice)) return {QUANTIZE::NONE, {1, {0}}, 0};
  Choice made = choice;
  made.strength = std::min(choice.strength, FULL);
  return made;
}

void coloured(Matching &matching, const PALETTE::Palette &palette) {
  for (const PALETTE::Swatch &swatch : palette.swatches)
    matching.swatches.push_back(PALETTE::colour(swatch));
  std::ranges::stable_sort(
    matching.swatches, {}, [](const PICTURE::Colour &colour) {
      return OKLAB::lab(LIGHT::light(colour)).l;
    });
  Vector<OKLAB::Lab> labs;
  for (const PICTURE::Colour &swatch : matching.swatches) {
    matching.lights.push_back(LIGHT::light(swatch));
    labs.push_back(OKLAB::lab(matching.lights.back()));
  }
  matching.grid = grid(std::move(labs));
}

}  // namespace

auto PIXELS::CONVERT::QUANTIZE::squares(Whole side) -> Ranks {
  Ranks ranks{side, {}};
  for (Whole place = 0; place < side * side; ++place)
    ranks.rank.push_back(
      PALETTE::BAYER::rank(side, place % side, place / side));
  return ranks;
}

auto PIXELS::CONVERT::QUANTIZE::match(
  Held source, const PALETTE::Palette &palette, const Choice &choice,
  const Rows &rows) -> Matching {
  Matching matching;
  matching.source = std::move(source);
  matching.choice = ::readied(choice);
  const auto &[w, h, pixels] = *matching.source;
  const auto &[from, count] = matching.rows = held(rows, h);
  const Flag bare = palette.swatches.empty();
  const auto first = pixels.begin() + std::ptrdiff_t(from * w);
  matching.row = bare ? from + count : from;
  matching.made = blank({w, count});
  if (bare) std::copy_n(first, count * w, matching.made.pixels.begin());
  matching.strength = Float(matching.choice.strength) / Float(FULL);
  if (const Vector<Whole> &rank = matching.choice.ranks.rank; !rank.empty())
    matching.levels = std::ranges::max(rank) + 1;
  ::coloured(matching, palette);
  return matching;
}
