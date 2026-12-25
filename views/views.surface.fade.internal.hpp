// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.surface.internal.hpp"

namespace PIXELS::VIEWS::SURFACE::FADE {

struct Sheet {
  Whole stamp = 0;
  Whole document = 0, layer = 0, level = 0;
  PICTURE::Picture picture;
  Vector<Whole> tiles;
  Vector<PICTURE::Channel> knots;
  Flag begun = false;
  Vector<Vector<Made>> rows;
  Whole landed = 0;
  Whole carried = 0;
  GFX::Handle texture = GFX::NONE;
  PICTURE::Size whole;
};

auto extent(const Sheet &sheet) -> PICTURE::Size;

auto seat(const Sheet &sheet, Whole knot) -> Seat;

constexpr Whole SHARES = 4;

void make(Sheet &sheet);

void carry(Sheet &sheet);

void leave(Sheet &sheet);

auto sheets() -> Map<Whole, Sheet> &;

void drop(Whole document);

void close();

auto ready(const Sheet &sheet) -> Flag;

enum Stand { NONE, MAKING, READY };

auto turn(
  Whole region, const Screen &screen, const Vector<Whole> &view, Whole level)
  -> Stand;

auto source(const Sheet &sheet, const Screen &screen) -> Source;

}  // namespace PIXELS::VIEWS::SURFACE::FADE
