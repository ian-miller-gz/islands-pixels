// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "picture.piece.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto full(const Mask &mask) -> Flag {
  return count(mask) == mask.size.w * mask.size.h;
}

}  // namespace

auto PIXELS::PICTURE::PIECE::cornered(Piece piece) -> Piece {
  const auto [w, h] = size(piece);
  piece.x = Integer(w);
  piece.y = Integer(h);
  return piece;
}

auto PIXELS::PICTURE::PIECE::shape(const Piece &piece) -> Selection {
  if (plain(piece)) return piece.mask;
  const Size lying = size(piece);
  return std::make_shared<const Mask>(
    ::full(*piece.mask) ? rest({lying, {}}) : mask(cornered(piece), lying));
}

auto PIXELS::PICTURE::PIECE::holds(const Piece &piece, Cell cell) -> Flag {
  const Cell from = corner(piece);
  const Size lying = size(piece);
  const Cell own{cell.x - from.x, cell.y - from.y};
  const Whole tile = seat(lying, own);
  if (tile == NONE) return false;
  const Row row = rows(cornered(piece), lying, tile)[Whole(own.y) % SIDE];
  return (row >> Whole(own.x) % SIDE & 1) != 0;
}

auto PIXELS::PICTURE::PIECE::pasted(const Picture &picture, Piece piece)
  -> Edit {
  Picture after = back(picture).after;
  piece.layer = after.aimed;
  piece.hole = {layer(after, after.aimed).tiles, std::move(after.selection)};
  after.selection = nullptr;
  after.piece = std::make_shared<const Piece>(std::move(piece));
  return edit(PIECED, picture, std::move(after));
}

auto PIXELS::PICTURE::PIECE::dropped(const Picture &picture) -> Edit {
  Picture after = picture;
  after.piece = nullptr;
  return edit(PIECED, picture, std::move(after));
}
