// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>
#include <utility>

#include "tools.recolour.hpp"

using namespace PIXELS::PICTURE;

auto PIXELS::TOOLS::RECOLOUR::tile(const Wearer &wearer, Colour colour)
  -> Tile {
  auto made = std::make_shared<Pixels>(*wearer.tile);
  Flag same = true;
  for (Whole y = 0; y < SIDE; ++y)
    for (Row left = wearer.rows[y]; left != 0; left &= left - 1) {
      Colour &pixel = (*made)[y * SIDE + Whole(std::countr_zero(left))];
      colour.alpha = pixel.alpha;
      same = same && pixel == colour;
      pixel = colour;
    }
  return same ? wearer.tile : Tile(std::move(made));
}
