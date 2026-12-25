// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.surface.made.hpp"
#include "views.surface.pace.hpp"

namespace PIXELS::VIEWS::SURFACE {

struct State {
  Whole changed = 1;
  std::array<Whole, LEVELS> written{};
  Flag rough = false;
};

struct Screen {
  Whole document = 0;
  Whole stamp = 0;
  PICTURE::Size size;
  GFX::Handle texture = GFX::NONE;
  std::array<PICTURE::Cell, LEVELS> places{};
  Vector<State> tiles;
  PICTURE::Picture laid;
  COMPOSITE::Flat flat;
  Whole version = 1;
  Whole seen = 0;
};

auto write(
  Screen &screen, const Vector<Made> &rows, const Span &span, Whole version)
  -> Whole;

void count(Whole tiles, Whole uploads);

auto screen(Whole document, PICTURE::Size size) -> Screen &;

auto found(Whole stamp) -> Screen *;

auto screens() -> Vector<Screen> &;

void drop(Whole document);

void compare(
  Screen &screen, const PICTURE::Picture &picture, const Pace &pace,
  Whole level);

auto hurry(Screen &screen, const Vector<Whole> &tiles, const Span &span)
  -> Whole;

auto freshen(Screen &screen, const Vector<Whole> &view, Whole level) -> Flag;

auto fresh(const Screen &screen, const Vector<Whole> &view, Whole level)
  -> Flag;

auto laid(const Screen &screen, const Vector<Whole> &view, Whole level) -> Flag;

auto owed(const State &state, const Span &span) -> Flag;

auto source(const Screen &screen, Whole level) -> Source;

auto sourced(
  Whole region, Screen &screen, const Vector<Whole> &view, Whole level)
  -> Source;

}  // namespace PIXELS::VIEWS::SURFACE
