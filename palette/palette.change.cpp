// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.change.hpp"

#include <algorithm>
#include <iterator>
#include <utility>

namespace {
using namespace PIXELS::PALETTE;

auto at(Vector<Swatch> &swatches, Whole place) {
  return swatches.begin() + Integer(std::min(place, swatches.size()));
}

}  // namespace

auto PIXELS::PALETTE::added(
  const Palette &palette, const Swatch &swatch, Whole gap) -> Palette {
  Palette after = palette;
  if (after.swatches.size() < MOST)
    after.swatches.insert(::at(after.swatches, gap), swatch);
  return after;
}

auto PIXELS::PALETTE::removed(const Palette &palette, Whole at) -> Palette {
  Palette after = palette;
  if (at < after.swatches.size())
    after.swatches.erase(::at(after.swatches, at));
  return after;
}

auto PIXELS::PALETTE::moved(const Palette &palette, Whole from, Whole gap)
  -> Palette {
  Palette after = palette;
  if (from >= after.swatches.size()) return after;
  const auto thing = ::at(after.swatches, from), to = ::at(after.swatches, gap);
  if (thing < to)
    std::rotate(thing, std::next(thing), to);
  else
    std::rotate(to, thing, std::next(thing));
  return after;
}

auto PIXELS::PALETTE::followed(Whole at, Whole from, Whole gap) -> Whole {
  const Whole to = gap > from ? gap - 1 : gap;
  if (at == from) return to;
  const Whole left = at > from ? at - 1 : at;
  return left >= to ? left + 1 : left;
}

auto PIXELS::PALETTE::lent(const Palette &palette, Whole from, Whole gap)
  -> Palette {
  if (from >= palette.swatches.size()) return palette;
  return added(palette, palette.swatches[from], gap);
}

auto PIXELS::PALETTE::joined(
  const Palette &palette, const Vector<Swatch> &swatches, Whole gap)
  -> Palette {
  Palette after = palette;
  for (const Swatch &swatch : swatches) {
    if (found(after, colour(swatch), NONE) != NONE) continue;
    after = added(after, swatch, gap++);
  }
  return after;
}
