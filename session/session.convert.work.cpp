// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../composite.hpp"
#include "session.convert.internal.hpp"

namespace {
using namespace PIXELS;
using SESSION::CONVERT::Making;

constexpr Whole TILES = 32;

void flattened(Making &making) {
  const PICTURE::Size size = making.picture.size;
  if (!making.flat)
    making.flat = std::make_shared<CONVERT::Raster>(CONVERT::blank(size));
  const Whole all = PICTURE::tiles(size);
  for (Whole left = TILES; left > 0 && making.tile < all; --left) {
    CONVERT::put(
      *making.flat, making.tile, COMPOSITE::tile(making.picture, making.tile));
    ++making.tile;
  }
}

}  // namespace

auto PIXELS::SESSION::CONVERT::turn(Making &making) -> Flag {
  const Flag flat = making.tile == PICTURE::tiles(making.picture.size);
  if (flat) return making.step(making);
  ::flattened(making);
  return false;
}
