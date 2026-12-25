// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "palette.change.hpp"
#include "palette.oklab.hpp"

namespace {
using namespace PIXELS::PALETTE;

constexpr LIGHT::Light WEIGHTS = {0.2126f, 0.7152f, 0.0722f};
constexpr Float MIDDLE = 0.179f;

auto wears(const Swatch &swatch, Colour colour) -> Flag {
  return swatch.red == colour.red && swatch.green == colour.green &&
         swatch.blue == colour.blue;
}

auto placed(Colour colour) -> OKLAB::Lab {
  return OKLAB::lab(LIGHT::light(colour));
}

}  // namespace

auto PIXELS::PALETTE::colour(const Swatch &swatch) -> Colour {
  return {swatch.red, swatch.green, swatch.blue, WHOLE};
}

auto PIXELS::PALETTE::swatch(Colour colour) -> Swatch {
  return {colour.red, colour.green, colour.blue, {}};
}

auto PIXELS::PALETTE::found(const Palette &palette, Colour colour, Whole hint)
  -> Whole {
  const Vector<Swatch> &swatches = palette.swatches;
  if (hint < swatches.size() && ::wears(swatches[hint], colour)) return hint;
  const auto first = std::ranges::find_if(
    swatches, [colour](const Swatch &one) { return ::wears(one, colour); });
  return first == swatches.end() ? NONE : Whole(first - swatches.begin());
}

auto PIXELS::PALETTE::nearest(const Palette &palette, Colour colour) -> Whole {
  const OKLAB::Lab wanted = ::placed(colour);
  const auto least = std::ranges::min_element(
    palette.swatches, {}, [&wanted](const Swatch &one) {
      return OKLAB::apart(::placed(PALETTE::colour(one)), wanted);
    });
  return least == palette.swatches.end()
           ? NONE
           : Whole(least - palette.swatches.begin());
}

auto PIXELS::PALETTE::turned(const Palette &before, const Palette &after)
  -> Turned {
  Turned turned;
  if (before.swatches.size() != after.swatches.size()) return turned;
  if (before.name != after.name) return turned;
  for (Whole at = 0; at < before.swatches.size(); ++at) {
    const Colour from = colour(before.swatches[at]);
    const Colour to = colour(after.swatches[at]);
    if (from == to) continue;
    if (turned.any) return {};
    turned = {from, to, true};
  }
  return turned;
}

auto PIXELS::PALETTE::dark(Colour colour) -> Flag {
  const auto [red, green, blue] = LIGHT::light(colour);
  return red * ::WEIGHTS.red + green * ::WEIGHTS.green +
           blue * ::WEIGHTS.blue <=
         ::MIDDLE;
}
