// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/graphics/backend/resources.hpp>

#include "../tools.hpp"
#include "views.ants.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Mask;
using PICTURE::Size;
namespace SELECT = TOOLS::SELECT;

constexpr Whole TEXEL = 8 * GFX::TEXTURES::STRIDE;

struct Block {
  Whole west, north, east, south;
};

auto texels(Size size) -> Size {
  return {(size.w + TEXEL - 1) / TEXEL, size.h};
}

auto blocks(const Vector<Whole> &tiles, Whole across) -> Vector<Block> {
  Vector<Block> rows;
  for (const Whole tile : tiles) {
    const Whole x = tile % across, y = tile / across;
    if (rows.empty() || rows.back().north != y)
      rows.push_back({x, y, x, y + 1});
    rows.back().east = x + 1;
  }
  Vector<Block> merged;
  for (const Block &row : rows)
    if (
      !merged.empty() && merged.back().south == row.north &&
      merged.back().west == row.west && merged.back().east == row.east)
      merged.back().south = row.south;
    else
      merged.push_back(row);
  return merged;
}

void written(GFX::Handle texture, const Mask &mask, const Block &block) {
  const Size whole = ::texels(mask.size);
  const Whole x = block.west * PICTURE::SIDE / ::TEXEL;
  const Whole y = block.north * PICTURE::SIDE;
  const Whole w = std::min(block.east * PICTURE::SIDE / ::TEXEL, whole.w) - x;
  const Whole h = std::min(block.south * PICTURE::SIDE, whole.h) - y;
  const Whole wide = w * GFX::TEXTURES::STRIDE;
  Vector<Byte> rows(wide * h);
  for (Whole down = block.north; down < block.south; ++down)
    for (Whole across = block.west; across < block.east; ++across) {
      const Whole tile = down * PICTURE::across(mask.size) + across;
      if (!mask.tiles.contains(tile)) continue;
      const SELECT::Packed packed = SELECT::packed(mask, tile);
      const Whole left = (across - block.west) * SELECT::BYTES;
      const Whole top = (down - block.north) * PICTURE::SIDE;
      for (Whole row = 0; row < PICTURE::SIDE && top + row < h; ++row)
        std::copy_n(
          packed.begin() + Integer(row * SELECT::BYTES),
          std::min(SELECT::BYTES, wide - left),
          rows.begin() + Integer((top + row) * wide + left));
    }
  GFX::TEXTURES::write(texture, rows.data(), x, y, w, h);
}

}  // namespace

auto PIXELS::VIEWS::ANTS::carry(Line &line, const PICTURE::Selection &mask)
  -> Whole {
  const Size size = mask->size;
  const Flag anew = line.texture == GFX::NONE || line.mask->size != size;
  if (anew) {
    TEXTURE::retire(line.texture);
    line.texture = TEXTURE::create(::texels(size));
  }
  const PICTURE::Selection last = std::exchange(line.mask, mask);
  if (line.texture == GFX::NONE) return 0;
  const Whole across = PICTURE::across(size);
  if (anew) {
    const Whole all = PICTURE::tiles(size);
    ::written(line.texture, *mask, {0, 0, across, all / across});
    return all;
  }
  const Vector<Whole> tiles = SELECT::changed(*last, *mask);
  for (const Block &block : ::blocks(tiles, across))
    ::written(line.texture, *mask, block);
  return tiles.size();
}
