// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "tools.clip.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Colour OPAQUE = {0, 0, 0, PALETTE::WHOLE};

auto less(const Tiles &tiles, const Mask &mask) -> Tiles {
  Vector<Patch> patches;
  for (const auto &[tile, rows] : mask.tiles)
    if (const Tile &held = at(tiles, tile))
      patches.push_back(
        {tile,
         rows == PICTURE::FULL ? nullptr : lay(held, rows, ::OPAQUE, true)});
  return patches.empty() ? tiles : with(tiles, patches);
}

}  // namespace

auto PIXELS::TOOLS::CLIP::cleared(const Picture &picture) -> Edit {
  if (picture.piece) return PIECE::dropped(picture);
  Picture after = picture;
  if (picture.selection) {
    Tiles &tiles = after.layers[place(picture, picture.aimed)].tiles;
    tiles = ::less(tiles, *picture.selection);
  }
  return edit(LAID, picture, std::move(after));
}
