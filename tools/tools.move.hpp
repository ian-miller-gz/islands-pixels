// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.clip.hpp"

namespace PIXELS::TOOLS::MOVE {

constexpr Whole LARGEST = 8;
constexpr Whole MOST = PICTURE::MOST;

enum Turn { LEFT, RIGHT, ACROSS, DOWN };

struct Lift {
  Flag copy = false;
  Flag outline = false;
  Flag cover = false;
};

struct Work {
  PICTURE::Picture before;
  Lift lift;
  PICTURE::PIECE::Work landing;
  CLIP::Work taking;
  PICTURE::Edit edit;
};

auto first(const PICTURE::Picture &picture) -> PICTURE::Piece;

auto outline(const PICTURE::Picture &picture) -> PICTURE::Piece;

auto begin(const PICTURE::Picture &picture, const Lift &lift) -> Work;

auto cost(const Work &work) -> Whole;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(Work &work) -> PICTURE::Edit;

auto placed(const PICTURE::Picture &picture, const PICTURE::Piece &lying)
  -> PICTURE::Picture;

auto outlined(const PICTURE::Picture &picture, const PICTURE::Piece &piece)
  -> PICTURE::Edit;

auto alike(const PICTURE::Piece &one, const PICTURE::Piece &other) -> Flag;

auto held(Integer x, Integer y, Flag straight) -> PICTURE::Cell;

auto moved(PICTURE::Piece piece, Integer x, Integer y, PICTURE::Size picture)
  -> PICTURE::Piece;

auto turned(PICTURE::Piece piece, Turn turn) -> PICTURE::Piece;

auto scaled(PICTURE::Piece piece, Whole times) -> PICTURE::Piece;

auto largest(const PICTURE::Piece &piece) -> Whole;

}  // namespace PIXELS::TOOLS::MOVE
