// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <memory>
#include <tuple>
#include <utility>

#include "tools.move.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto lies(const Piece &piece) {
  return std::tuple(
    piece.x, piece.y, piece.flipped, piece.quarters, piece.scale, piece.cover);
}

auto walled(Integer from, Whole side, Whole picture, Integer by) -> Integer {
  const Integer least = std::min(from, 1 - Integer(side));
  const Integer most = std::max(from, Integer(picture) - 1);
  return std::clamp(from + by, least, most) - from;
}

}  // namespace

auto PIXELS::TOOLS::MOVE::alike(const Piece &one, const Piece &other) -> Flag {
  return ::lies(one) == ::lies(other);
}

auto PIXELS::TOOLS::MOVE::held(Integer x, Integer y, Flag straight) -> Cell {
  if (!straight) return {x, y};
  return std::abs(x) < std::abs(y) ? Cell{0, y} : Cell{x, 0};
}

auto PIXELS::TOOLS::MOVE::moved(Piece piece, Integer x, Integer y, Size picture)
  -> Piece {
  const Cell from = PIECE::corner(piece);
  const Size lying = PIECE::size(piece);
  const Integer across = ::walled(from.x, lying.w, picture.w, x);
  const Integer down = ::walled(from.y, lying.h, picture.h, y);
  piece.x += 2 * across;
  piece.y += 2 * down;
  piece.moved = piece.moved || across != 0 || down != 0;
  return piece;
}

auto PIXELS::TOOLS::MOVE::placed(const Picture &picture, const Piece &lying)
  -> Picture {
  Picture after = picture;
  Piece piece = *picture.piece;
  std::tie(
    piece.x, piece.y, piece.flipped, piece.quarters, piece.scale, piece.cover) =
    ::lies(lying);
  piece.moved = piece.moved || lying.moved;
  after.piece = std::make_shared<const Piece>(std::move(piece));
  return after;
}

auto PIXELS::TOOLS::MOVE::outlined(const Picture &picture, const Piece &piece)
  -> Edit {
  Picture after = picture;
  after.selection =
    std::make_shared<const Mask>(PIECE::mask(piece, picture.size));
  return edit(SELECTED, picture, std::move(after));
}
