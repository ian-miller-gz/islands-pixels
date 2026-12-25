// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstring>

#include "composite.sum.hpp"
#include "composite.thumb.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using COMPOSITE::THUMB::Part;

constexpr Whole BYTES = sizeof(Colour);

auto near(Whole value, Whole by) -> Whole { return (value + by / 2) / by; }

auto fitted(Whole side, Whole longer, Whole most) -> Whole {
  if (longer <= most) return side * (most / longer);
  return std::max<Whole>(::near(side * most, longer), 1);
}

auto mean(const Tiles &tiles, const Window &window) -> Colour {
  COMPOSITE::Sum sum;
  for (const Whole tile : met(tiles.size, window))
    if (at(tiles, tile))
      COMPOSITE::add(sum, at(tiles, tile), corner(tiles.size, tile), window);
  return COMPOSITE::mean(sum, window);
}

}  // namespace

auto PIXELS::COMPOSITE::THUMB::fit(Size size, Whole side) -> Size {
  const Whole longer = std::max(size.w, size.h);
  return {::fitted(size.w, longer, side), ::fitted(size.h, longer, side)};
}

auto PIXELS::COMPOSITE::THUMB::covered(Size size, Size fit, const Part &part)
  -> Window {
  const Whole x = part.x * size.w / fit.w, y = part.y * size.h / fit.h;
  const Whole east = (part.x + part.w) * size.w / fit.w;
  const Whole south = (part.y + part.h) * size.h / fit.h;
  return {
    {Integer(x), Integer(y)},
    {Integer(std::max(east, x + 1)), Integer(std::max(south, y + 1))}};
}

auto PIXELS::COMPOSITE::THUMB::part(Size size, Whole side, Whole tile) -> Part {
  const Size fit = THUMB::fit(size, side);
  const Cell from = corner(size, tile);
  const Whole x = Whole(from.x), y = Whole(from.y);
  const Whole east = std::min(x + SIDE, size.w) * fit.w;
  const Whole south = std::min(y + SIDE, size.h) * fit.h;
  const Whole west = x * fit.w / size.w, north = y * fit.h / size.h;
  return {
    west, north, (east + size.w - 1) / size.w - west,
    (south + size.h - 1) / size.h - north};
}

auto PIXELS::COMPOSITE::THUMB::read(Size size, Whole side, const Part &part)
  -> Vector<Whole> {
  return met(size, THUMB::covered(size, fit(size, side), part));
}

void PIXELS::COMPOSITE::THUMB::lay(
  const Layer &layer, Size size, const Part &part, Vector<Byte> &cell,
  Whole side) {
  const Size fit = THUMB::fit(size, side);
  for (Whole y = part.y; y < part.y + part.h; ++y)
    for (Whole x = part.x; x < part.x + part.w; ++x) {
      const Colour one =
        ::mean(layer.tiles, THUMB::covered(size, fit, {x, y, 1, 1}));
      std::memcpy(&cell[(y * side + x) * ::BYTES], &one, ::BYTES);
    }
}
