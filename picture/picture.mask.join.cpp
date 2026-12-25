// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.mask.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using Join = auto (*)(Row one, Row other) -> Row;

constexpr Integer STEP = SIDE;

auto joined(const Mask &one, const Mask &other, Join join) -> Mask {
  if (other.size != one.size)
    return ::joined(one, shifted(other, 0, 0, one.size), join);
  Mask made{one.size, {}};
  for (const Mask *mask : {&one, &other})
    for (const auto &[tile, held] : mask->tiles) {
      if (mask == &other && one.tiles.contains(tile)) continue;
      const Rows first = rows(one, tile), second = rows(other, tile);
      Rows whole{};
      for (Whole y = 0; y < SIDE; ++y) whole[y] = join(first[y], second[y]);
      put(made, tile, whole);
    }
  return made;
}

void copied(const Rows &source, Cell by, Rows &made) {
  for (Integer y = 0; y < ::STEP; ++y) {
    const Integer from = y - by.y;
    if (from < 0 || from >= ::STEP) continue;
    const Row row = source[Whole(from)];
    made[Whole(y)] |= by.x < 0 ? row >> -by.x : row << by.x;
  }
}

}  // namespace

auto PIXELS::PICTURE::added(const Mask &one, const Mask &other) -> Mask {
  return ::joined(one, other, [](Row a, Row b) { return a | b; });
}

auto PIXELS::PICTURE::less(const Mask &one, const Mask &other) -> Mask {
  return ::joined(one, other, [](Row a, Row b) { return a & ~b; });
}

auto PIXELS::PICTURE::both(const Mask &one, const Mask &other) -> Mask {
  return ::joined(one, other, [](Row a, Row b) { return a & b; });
}

auto PIXELS::PICTURE::rest(const Mask &mask) -> Mask {
  Mask made{mask.size, {}};
  for (Whole tile = 0; tile < tiles(mask.size); ++tile) {
    Rows held = rows(mask, tile);
    for (Row &row : held) row = ~row;
    put(made, tile, held);
  }
  return made;
}

auto PIXELS::PICTURE::gathered(const Mask &mask, Cell from) -> Rows {
  Rows made{};
  const Window window{from, {from.x + ::STEP, from.y + ::STEP}};
  for (const Whole tile : met(mask.size, window)) {
    const auto found = mask.tiles.find(tile);
    if (found == mask.tiles.end()) continue;
    const Cell lies = corner(mask.size, tile);
    ::copied(found->second, {lies.x - from.x, lies.y - from.y}, made);
  }
  return made;
}

auto PIXELS::PICTURE::shifted(const Mask &mask, Integer x, Integer y, Size size)
  -> Mask {
  Mask made{size, {}};
  Window lies = box(mask);
  lies = {{lies.from.x + x, lies.from.y + y}, {lies.to.x + x, lies.to.y + y}};
  for (const Whole tile : met(size, lies)) {
    const Cell at = corner(size, tile);
    put(made, tile, gathered(mask, {at.x - x, at.y - y}));
  }
  return made;
}
