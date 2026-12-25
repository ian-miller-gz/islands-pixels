// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "tools.move.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Whole QUARTERS = 4;

struct Way {
  Flag flips = false;
  Whole quarters = 0;
};
constexpr ::Way WAYS[] = {{false, 3}, {false, 1}, {true, 0}, {true, 2}};

auto single(const Piece &piece) -> Flag {
  return piece.mask->size == Size{1, 1};
}

}  // namespace

auto PIXELS::TOOLS::MOVE::turned(Piece piece, Turn turn) -> Piece {
  if (::single(piece)) return piece;
  const auto &[flips, quarters] = ::WAYS[turn];
  if (flips) {
    piece.flipped = !piece.flipped;
    piece.quarters = ::QUARTERS - piece.quarters;
  }
  piece.quarters = (piece.quarters + quarters) % ::QUARTERS;
  piece.moved = true;
  return piece;
}

auto PIXELS::TOOLS::MOVE::largest(const Piece &piece) -> Whole {
  const auto [w, h] = piece.mask->size;
  return std::clamp<Whole>(MOST / std::max<Whole>({w, h, 1}), 1, LARGEST);
}

auto PIXELS::TOOLS::MOVE::scaled(Piece piece, Whole times) -> Piece {
  const Whole scale = std::clamp<Whole>(times, 1, largest(piece));
  if (std::exchange(piece.scale, scale) != scale) piece.moved = true;
  return piece;
}
