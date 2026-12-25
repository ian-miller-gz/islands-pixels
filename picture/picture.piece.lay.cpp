// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <utility>

#include "../cartridge.hpp"
#include "picture.mask.internal.hpp"
#include "picture.piece.internal.hpp"
#include "picture.tiles.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Integer STEP = SIDE;
struct Way {
  Integer column = 0, row = 0;
};
struct Turn {
  Way across, down;
};
constexpr Turn TURNS[] = {
  {{1, 0}, {0, 1}}, {{0, 1}, {-1, 0}}, {{-1, 0}, {0, -1}}, {{0, -1}, {1, 0}}};

auto led(const Way &way, Cell cell, Whole side) -> Integer {
  const Integer start = way.column + way.row < 0 ? Integer(side) - 1 : 0;
  return start + way.column * cell.x + way.row * cell.y;
}

template <typename Each>
void walked(const Piece &piece, Cell from, Each each) {
  const Size taken = piece.mask->size, lying = PIECE::size(piece);
  const Integer scale = Integer(piece.scale);
  const Integer w = Integer(lying.w), h = Integer(lying.h);
  Turn turn = ::TURNS[piece.quarters % std::size(::TURNS)];
  if (piece.flipped) turn.across = {-turn.across.column, -turn.across.row};
  for (Integer y = std::max<Integer>(0, -from.y);
       y < std::min(::STEP, h - from.y); ++y)
    for (Integer x = std::max<Integer>(0, -from.x);
         x < std::min(::STEP, w - from.x); ++x) {
      const Cell cell{(from.x + x) / scale, (from.y + y) / scale};
      each(
        Whole(y * ::STEP + x),
        Cell{
          ::led(turn.across, cell, taken.w), ::led(turn.down, cell, taken.h)});
    }
}

auto apart(const Piece &piece, Size picture, Whole tile) -> Cell {
  const Cell at = corner(picture, tile), lies = PIECE::corner(piece);
  return {at.x - lies.x, at.y - lies.y};
}

auto within(Cell cell) -> Whole {
  return Whole(cell.y) % SIDE * SIDE + Whole(cell.x) % SIDE;
}

}  // namespace

auto PIXELS::PICTURE::PIECE::rows(const Piece &piece, Size picture, Whole tile)
  -> Rows {
  const Cell from = ::apart(piece, picture, tile);
  Rows made{};
  if (plain(piece)) {
    made = gathered(*piece.mask, from);
  } else {
    Whole last = NONE;
    Rows held{};
    ::walked(piece, from, [&](Whole place, Cell taken) {
      const Whole now = seat(piece.mask->size, taken), lies = ::within(taken);
      if (std::exchange(last, now) != now)
        held = PICTURE::rows(*piece.mask, now);
      made[place / SIDE] |= (held[lies / SIDE] >> lies % SIDE & 1)
                            << place % SIDE;
    });
  }
  const Rows free = inside(picture, tile);
  for (Whole y = 0; y < SIDE; ++y) made[y] &= free[y];
  return made;
}

auto PIXELS::PICTURE::PIECE::colours(
  const Piece &piece, Size picture, Whole tile) -> Tile {
  const Cell from = ::apart(piece, picture, tile);
  if (plain(piece)) return gathered(piece.tiles, from);
  auto made = std::make_shared<Pixels>();
  Whole last = NONE;
  const Pixels *held = nullptr;
  ::walked(piece, from, [&](Whole place, Cell taken) {
    const Whole now = seat(piece.tiles.size, taken);
    if (std::exchange(last, now) != now) held = at(piece.tiles, now).get();
    if (held != nullptr) (*made)[place] = (*held)[::within(taken)];
  });
  return shared(std::move(made));
}
