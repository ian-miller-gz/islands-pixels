// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.pen.hpp"
#include "journal.record.hpp"

namespace PIXELS::JOURNAL::PARTS {

enum Part {
  SIZE = 1,
  CELL = 2,
  NEXT = 4,
  STACK = 8,
  SELECTION = 16,
  PIECE = 32,
  PALETTE = 64,
  MACHINE = 128
};
constexpr Whole ALL = 255;

enum Own { FACTS = 1, TILES = 2 };

enum Shown { SHOWN = 1, LOCKED = 2 };

enum Lie { FLIPPED = 1, COVER = 2, CHOSEN = 4, MOVED = 8 };

enum Named { NOTHING, WRITTEN, KNOWN };

struct Known {
  Vector<PICTURE::Tiles> tables;
  Vector<PICTURE::Selection> masks;
};

auto known(const PICTURE::Picture &before) -> Known;

struct Making {
  Pen &pen;
  Bytes &out;
  Known known;
};

void made(Pen &pen, const Step &step);
void made(Pen &pen, const Walk &walk);

void add(
  Making &making, const PICTURE::Picture &before,
  const PICTURE::Picture &after);

void table(
  Making &making, const PICTURE::Tiles &old, const PICTURE::Tiles &tiles);

void mask(Making &making, const PICTURE::Selection &mask);

void layers(
  Making &making, const PICTURE::Picture &before,
  const PICTURE::Picture &after);

void piece(
  Making &making, const PICTURE::Picture &before,
  const PICTURE::Picture &after);

}  // namespace PIXELS::JOURNAL::PARTS
