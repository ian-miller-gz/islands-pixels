// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "composite.sheet.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto pixel(const Picture &picture, const Layer &layer, Cell cell) -> Colour {
  if (!picture.piece || picture.piece->layer != layer.number)
    return PICTURE::colour(layer.tiles, cell);
  const Whole tile = seat(picture.size, cell);
  const Tile held =
    tile == NONE ? nullptr : COMPOSITE::own(picture, layer, tile);
  if (!held) return {};
  return (*held)[Whole(cell.y) % SIDE * SIDE + Whole(cell.x) % SIDE];
}

auto flattened(const Picture &picture) -> Picture {
  Vector<Patch> patches;
  for (Whole tile = 0; tile < tiles(picture.size); ++tile)
    patches.push_back({tile, COMPOSITE::tile(picture, tile)});
  Picture flat = create(picture.size);
  flat.layers.front().tiles = with({picture.size, nullptr}, patches);
  return flat;
}

}  // namespace

auto PIXELS::COMPOSITE::colour(const Picture &picture, Cell cell) -> Colour {
  Colour under;
  for (const Layer &layer : picture.layers)
    if (layer.facts.shown)
      under = laid(
        ::pixel(picture, layer, cell), under, layer.facts.blend,
        layer.facts.opacity);
  return under;
}

auto PIXELS::COMPOSITE::aimed(const Picture &picture, Cell cell) -> Colour {
  return ::pixel(picture, layer(picture, picture.aimed), cell);
}

auto PIXELS::COMPOSITE::reader(Picture picture, Flag shown) -> SEARCH::Reader {
  return [picture = std::move(picture), shown](Whole tile) {
    return shown ? COMPOSITE::tile(picture, tile)
                 : own(picture, layer(picture, picture.aimed), tile);
  };
}

auto PIXELS::COMPOSITE::digest(const Picture &picture) -> Word {
  return PICTURE::digest(::flattened(picture));
}
