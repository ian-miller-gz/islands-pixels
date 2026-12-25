// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.tiles.internal.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto taken(const Pixels &whole, const Rows &rows) -> Tile {
  auto made = std::make_shared<Pixels>();
  for (Whole place = 0; place < made->size(); ++place)
    if ((rows[place / SIDE] >> place % SIDE & 1) != 0)
      (*made)[place] = whole[place];
  return shared(std::move(made));
}

}  // namespace

auto PIXELS::PICTURE::filled(Size size, Colour colour) -> Tiles {
  const Tile whole = tile(colour);
  Vector<Patch> patches;
  if (!whole) return {size, nullptr};
  for (Whole place = 0; place < tiles(size); ++place) {
    const Rows rows = inside(size, place);
    patches.push_back({place, rows == FULL ? whole : ::taken(*whole, rows)});
  }
  return with({size, nullptr}, patches);
}
