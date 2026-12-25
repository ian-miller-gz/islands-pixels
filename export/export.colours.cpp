// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <tuple>

#include "export.hpp"

using PIXELS::PICTURE::Colour;

auto PIXELS::EXPORT::before(Colour one, Colour two) -> Flag {
  return std::tie(one.alpha, one.red, one.green, one.blue) <
         std::tie(two.alpha, two.red, two.green, two.blue);
}

auto PIXELS::EXPORT::plain(Colour colour) -> Colour {
  return colour.alpha == 0 ? Colour{} : colour;
}

auto PIXELS::EXPORT::counted(Vector<Colour> &colours, const Vector<Colour> &row)
  -> Flag {
  const Colour *last = nullptr;
  for (const Colour &pixel : row) {
    if (last != nullptr && *last == pixel) continue;
    last = &pixel;
    const Colour colour = plain(pixel);
    const auto at = std::ranges::lower_bound(colours, colour, before);
    if (at != colours.end() && *at == colour) continue;
    if (colours.size() == COLOURS) return false;
    colours.insert(at, colour);
  }
  return true;
}
