// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.small.hpp"

#include <cstring>
#include <utility>

#include "composite.hpp"
#include "composite.thumb.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using COMPOSITE::SMALL::Work;
namespace THUMB = COMPOSITE::THUMB;

constexpr Whole BYTES = sizeof(Colour);

void add(Work &work, Whole tile) {
  const Tile held = COMPOSITE::tile(work.picture, tile);
  if (!held) return;
  const Size size = work.picture.size;
  const THUMB::Part part = THUMB::part(size, work.side, tile);
  for (Whole y = part.y; y < part.y + part.h; ++y)
    for (Whole x = part.x; x < part.x + part.w; ++x)
      COMPOSITE::add(
        work.sums[y * work.fit.w + x], held, corner(size, tile),
        THUMB::covered(size, work.fit, {x, y, 1, 1}));
}

}  // namespace

auto PIXELS::COMPOSITE::SMALL::begin(Picture picture, Whole side) -> Work {
  const Size fit = THUMB::fit(picture.size, side);
  return {std::move(picture), side, 0, fit, Vector<Sum>(fit.w * fit.h)};
}

auto PIXELS::COMPOSITE::SMALL::turn(Work &work, Whole tiles) -> Flag {
  const Whole all = PICTURE::tiles(work.picture.size);
  for (; tiles > 0 && work.tile < all; --tiles) ::add(work, work.tile++);
  return work.tile == all;
}

auto PIXELS::COMPOSITE::SMALL::done(const Work &work) -> Vector<Byte> {
  const auto &[picture, side, tile, fit, sums] = work;
  Vector<Byte> made(side * side * ::BYTES);
  const Whole west = (side - fit.w) / 2, north = (side - fit.h) / 2;
  for (Whole y = 0; y < fit.h; ++y)
    for (Whole x = 0; x < fit.w; ++x) {
      const Colour one = mean(
        sums[y * fit.w + x], THUMB::covered(picture.size, fit, {x, y, 1, 1}));
      std::memcpy(
        &made[((north + y) * side + west + x) * ::BYTES], &one, ::BYTES);
    }
  return made;
}
