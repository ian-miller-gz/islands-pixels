// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.clip.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto empty(const Window &window) -> Flag {
  return window.from.x >= window.to.x || window.from.y >= window.to.y;
}

auto holds(const Window &whole, const Window &part) -> Flag {
  return part.from.x >= whole.from.x && part.from.y >= whole.from.y &&
         part.to.x <= whole.to.x && part.to.y <= whole.to.y;
}

auto meets(const Window &one, const Window &other) -> Flag {
  return one.from.x < other.to.x && other.from.x < one.to.x &&
         one.from.y < other.to.y && other.from.y < one.to.y;
}

}  // namespace

auto PIXELS::TOOLS::CLIP::placed(
  const Clip &clip, Size picture, const Window &seen) -> Cell {
  const Integer w = Integer(clip.size.w), h = Integer(clip.size.h);
  const Window whole = window(picture);
  const auto &[from, to] = ::empty(seen) ? whole : seen;
  const Window old{clip.from, {clip.from.x + w, clip.from.y + h}};
  if (::holds(whole, old) && ::meets(old, {from, to})) return clip.from;
  return {floored(from.x + to.x - w, 2), floored(from.y + to.y - h, 2)};
}

auto PIXELS::TOOLS::CLIP::piece(const Clip &clip, Cell at) -> Piece {
  return {
    .tiles = clip.tiles,
    .mask = clip.mask,
    .x = 2 * at.x + Integer(clip.size.w),
    .y = 2 * at.y + Integer(clip.size.h)};
}
