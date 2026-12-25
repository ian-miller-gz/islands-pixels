// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.surface.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto cut(const Colour *rows, Whole stride, Size part) -> Vector<Colour> {
  Vector<Colour> made;
  made.reserve(part.w * part.h);
  for (Whole y = 0; y < part.h; ++y)
    made.insert(made.end(), rows + y * stride, rows + y * stride + part.w);
  return made;
}

}  // namespace

auto PIXELS::VIEWS::SURFACE::part(Size size, Whole tile, Whole level) -> Size {
  const Cell at = corner(size, tile);
  const Size inside{
    std::min(SIDE, size.w - Whole(at.x)), std::min(SIDE, size.h - Whole(at.y))};
  return COMPOSITE::halved(inside, level);
}

auto PIXELS::VIEWS::SURFACE::made(
  Size size, Whole tile, const Tile &laid, const Span &span) -> Made {
  static const Pixels CLEAR{};
  Made made{.tile = tile};
  const Size inside = part(size, tile, 0);
  if (span.from == 0)
    made.levels[0] = ::cut((laid ? *laid : CLEAR).data(), SIDE, inside);
  if (span.from + span.count == 1) return made;
  const COMPOSITE::Halves halves =
    COMPOSITE::halves(laid, inside, span.from + span.count - 1);
  for (Whole level = std::max<Whole>(span.from, 1);
       level < span.from + span.count; ++level)
    made.levels[level] = ::cut(
      halves.pictures[level - 1].data(), SIDE >> level,
      part(size, tile, level));
  return made;
}
