// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <span>

#include <island/graphics/backend/resources.hpp>

#include "views.surface.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using namespace PIXELS::VIEWS;
using SURFACE::Made;
using SURFACE::Seat;
using Band = std::span<const Made *const>;

void band(const Seat &seat, Band tiles) {
  const Whole first = tiles.front()->tile;
  const Cell from = corner(seat.size, first);
  Size whole = SURFACE::part(seat.size, first, seat.level);
  whole.w = 0;
  for (const Made *made : tiles)
    whole.w += SURFACE::part(seat.size, made->tile, seat.level).w;
  Vector<Colour> rows(whole.w * whole.h);
  Whole x = 0;
  for (const Made *made : tiles) {
    const Vector<Colour> &colours = made->levels[seat.level];
    const Whole wide = colours.size() / whole.h;
    for (Whole y = 0; y < whole.h; ++y)
      std::copy_n(
        colours.begin() + Integer(y * wide), wide,
        rows.begin() + Integer(y * whole.w + x));
    x += wide;
  }
  GFX::TEXTURES::write(
    seat.texture, rows.data(), Whole(seat.at.x + (from.x >> seat.level)),
    Whole(seat.at.y + (from.y >> seat.level)), whole.w, whole.h);
}

auto follows(Size size, const Made &one, const Made &other) -> Flag {
  return other.tile == one.tile + 1 && other.tile % across(size) != 0;
}

}  // namespace

void PIXELS::VIEWS::SURFACE::carry(
  const Seat &seat, const Vector<const Made *> &rows) {
  for (Whole from = 0, to = 1; from < rows.size(); from = to++) {
    while (to < rows.size() && ::follows(seat.size, *rows[to - 1], *rows[to]))
      ++to;
    ::band(seat, Band(rows).subspan(from, to - from));
  }
}
