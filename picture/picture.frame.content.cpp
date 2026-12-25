// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "picture.frame.hpp"
#include "picture.piece.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::PICTURE;

struct Found {
  Size size;
  Flag any = false;
  Window box;
};

auto held(const Found &found, Whole tile) -> Flag {
  const Cell from = corner(found.size, tile), to = window(found.size).to;
  const Integer step = SIDE;
  const auto &[least, most] = found.box;
  return found.any && from.x >= least.x && from.y >= least.y &&
         std::min(from.x + step, to.x) <= most.x &&
         std::min(from.y + step, to.y) <= most.y;
}

void widened(Found &found, const Window &by) {
  Window &box = found.box;
  if (!found.any) box = by;
  found.any = true;
  box.from = {std::min(box.from.x, by.from.x), std::min(box.from.y, by.from.y)};
  box.to = {std::max(box.to.x, by.to.x), std::max(box.to.y, by.to.y)};
}

void scanned(Found &found, Whole tile, const Tile &pixels) {
  if (!pixels || ::held(found, tile)) return;
  Mask mask{found.size, {}};
  put(mask, tile, PICTURE::drawn(pixels));
  if (!mask.tiles.empty()) ::widened(found, box(mask));
}

void scanned(Found &found, const Tiles &layer) {
  if (!layer.table) return;
  for (Whole tile = 0; tile < layer.table->size(); ++tile)
    ::scanned(found, tile, at(layer, tile));
}

auto freed(const Tiles &layer, const Vector<Whole> &reached) -> Tiles {
  Vector<Patch> patches;
  for (const Whole tile : reached) patches.push_back({tile, nullptr});
  return with(layer, patches);
}

void landed(Found &found, const Tiles &layer, const Piece &piece) {
  const Vector<Whole> reached = PIECE::reached(piece, found.size);
  ::scanned(found, ::freed(layer, reached));
  for (const Whole tile : reached)
    if (!::held(found, tile))
      ::scanned(
        found, tile, PIECE::laid(at(layer, tile), piece, found.size, tile));
}

}  // namespace

auto PIXELS::PICTURE::FRAME::content(const Picture &picture, Frame &frame)
  -> Flag {
  Found found{picture.size};
  const Piece *piece = picture.piece.get();
  for (const auto &[number, facts, tiles] : picture.layers)
    if (piece != nullptr && piece->layer == number)
      ::landed(found, tiles, *piece);
    else
      ::scanned(found, tiles);
  if (found.any) frame = framed(found.box);
  return found.any;
}
