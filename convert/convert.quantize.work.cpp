// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "convert.quantize.match.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::QUANTIZE;

constexpr void (*WAYS[])(Matching &) = {ordered, ordered, diffused};

}  // namespace

auto PIXELS::CONVERT::QUANTIZE::nearest(
  Matching &matching, const PALETTE::LIGHT::Light &light) -> Whole {
  return nearest(matching.grid, PALETTE::OKLAB::lab(light));
}

void PIXELS::CONVERT::QUANTIZE::wear(
  Matching &matching, Whole place, Whole swatch) {
  PICTURE::Colour &pixel =
    matching.made.pixels[place - matching.rows.from * matching.source->w];
  pixel = matching.swatches[swatch];
  pixel.alpha = matching.source->pixels[place].alpha;
}

auto PIXELS::CONVERT::QUANTIZE::turn(Matching &matching, Whole rows) -> Flag {
  const Whole end = matching.rows.from + matching.rows.count;
  for (; rows > 0 && matching.row < end; --rows) {
    ::WAYS[matching.choice.dither](matching);
    ++matching.row;
  }
  return matching.row == end;
}

auto PIXELS::CONVERT::QUANTIZE::done(Matching &matching) -> Raster {
  return std::move(matching.made);
}
