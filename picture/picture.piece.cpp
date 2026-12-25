// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.piece.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Colour OPAQUE = {0, 0, 0, PALETTE::WHOLE};

auto held(const Tile &tile, const Rows &rows) -> Flag {
  const Rows whole = drawn(tile);
  for (Whole y = 0; y < SIDE; ++y)
    if ((whole[y] & ~rows[y]) != 0) return false;
  return true;
}

}  // namespace

auto PIXELS::PICTURE::PIECE::size(const Piece &piece) -> Size {
  const Size taken = piece.mask->size;
  const Size turned = piece.quarters % 2 == 0 ? taken : Size{taken.h, taken.w};
  return {turned.w * piece.scale, turned.h * piece.scale};
}

auto PIXELS::PICTURE::PIECE::corner(const Piece &piece) -> Cell {
  const Size lying = size(piece);
  return {
    floored(piece.x - Integer(lying.w), 2),
    floored(piece.y - Integer(lying.h), 2)};
}

auto PIXELS::PICTURE::PIECE::plain(const Piece &piece) -> Flag {
  return !piece.flipped && piece.quarters == 0 && piece.scale == 1;
}

auto PIXELS::PICTURE::PIECE::mask(const Piece &piece, Size picture) -> Mask {
  const Cell from = corner(piece);
  if (plain(piece)) return shifted(*piece.mask, from.x, from.y, picture);
  Mask mask{picture, {}};
  for (const Whole tile : reached(piece, picture))
    put(mask, tile, rows(piece, picture, tile));
  return mask;
}

auto PIXELS::PICTURE::PIECE::reached(const Piece &piece, Size picture)
  -> Vector<Whole> {
  const Cell from = corner(piece);
  const Size lying = size(piece);
  return met(
    picture, {from, {from.x + Integer(lying.w), from.y + Integer(lying.h)}});
}

auto PIXELS::PICTURE::PIECE::laid(
  const Tile &under, const Piece &piece, Size picture, Whole tile) -> Tile {
  const Rows mine = rows(piece, picture, tile);
  if (mine == Rows{}) return under;
  const Tile top = colours(piece, picture, tile);
  const Tile base = piece.cover ? lay(under, mine, ::OPAQUE, true) : under;
  if (!base && ::held(top, mine)) return top;
  return lay(base, mine, top, false);
}
