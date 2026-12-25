// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "picture.piece.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto freed(const Picture &picture, const Tiles &tiles, Selection selection)
  -> Picture {
  Picture after = picture;
  const Whole found = place(picture, picture.piece->layer);
  if (found != NONE) after.layers[found].tiles = tiles;
  after.selection = std::move(selection);
  after.piece = nullptr;
  return after;
}

auto landed(PIECE::Work &work) -> Edit {
  const Picture &before = work.before;
  const Piece &piece = *before.piece;
  Selection selection;
  if (piece.chosen && !work.mask.tiles.empty())
    selection = std::make_shared<const Mask>(std::move(work.mask));
  return edit(
    PIECED, before,
    ::freed(
      before, with(layer(before, piece.layer).tiles, work.patches),
      std::move(selection)));
}

void laid(PIECE::Work &work, Whole tile) {
  const Picture &before = work.before;
  const Piece &piece = *before.piece;
  const Tile &under = at(layer(before, piece.layer).tiles, tile);
  Tile made = PIECE::laid(under, piece, before.size, tile);
  if (made != under) work.patches.push_back({tile, std::move(made)});
  if (piece.chosen) put(work.mask, tile, PIECE::rows(piece, before.size, tile));
}

}  // namespace

auto PIXELS::PICTURE::PIECE::begin(const Picture &picture) -> Work {
  Work work;
  work.before = picture;
  work.mask.size = picture.size;
  work.edit = {PIECED, picture, picture};
  if (picture.piece) work.reached = reached(*picture.piece, picture.size);
  return work;
}

auto PIXELS::PICTURE::PIECE::turn(Work &work, Whole tiles) -> Flag {
  if (!work.before.piece) return true;
  for (; tiles > 0 && work.next < work.reached.size(); --tiles, ++work.next)
    ::laid(work, work.reached[work.next]);
  if (work.next < work.reached.size()) return false;
  work.edit = ::landed(work);
  return true;
}

auto PIXELS::PICTURE::PIECE::done(Work &work) -> Edit {
  return std::move(work.edit);
}

auto PIXELS::PICTURE::PIECE::back(const Picture &picture) -> Edit {
  if (!picture.piece) return {PIECED, picture, picture};
  const Hole &hole = picture.piece->hole;
  return edit(PIECED, picture, ::freed(picture, hole.tiles, hole.selection));
}
