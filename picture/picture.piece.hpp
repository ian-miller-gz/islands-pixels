// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.edit.hpp"

namespace PIXELS::PICTURE::PIECE {

constexpr Whole LIVE = 64;

auto size(const Piece &piece) -> Size;

auto corner(const Piece &piece) -> Cell;

auto mask(const Piece &piece, Size picture) -> Mask;

auto cornered(Piece piece) -> Piece;

auto shape(const Piece &piece) -> Selection;

auto holds(const Piece &piece, Cell cell) -> Flag;

auto reached(const Piece &piece, Size picture) -> Vector<Whole>;

auto laid(const Tile &under, const Piece &piece, Size picture, Whole tile)
  -> Tile;

struct Work {
  Picture before;
  Vector<Whole> reached;
  Whole next = 0;
  Vector<Patch> patches;
  Mask mask;
  Edit edit;
};

auto begin(const Picture &picture) -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(Work &work) -> Edit;

auto pasted(const Picture &picture, Piece piece) -> Edit;

auto dropped(const Picture &picture) -> Edit;

auto back(const Picture &picture) -> Edit;

}  // namespace PIXELS::PICTURE::PIECE
