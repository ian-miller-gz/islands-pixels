// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "views.surface.hpp"

namespace PIXELS::VIEWS::SURFACE {

constexpr Whole LEVELS = COMPOSITE::HALVES + 1;

struct Span {
  Whole from = 0, count = LEVELS;
};

struct Made {
  Whole tile = 0;
  std::array<Vector<PICTURE::Colour>, LEVELS> levels;
};

auto made(
  PICTURE::Size size, Whole tile, const PICTURE::Tile &laid, const Span &span)
  -> Made;

auto part(PICTURE::Size size, Whole tile, Whole level) -> PICTURE::Size;

struct Seat {
  GFX::Handle texture = GFX::NONE;
  PICTURE::Size size;
  PICTURE::Cell at;
  Whole level = 0;
};

void carry(const Seat &seat, const Vector<const Made *> &rows);

struct Source {
  Seat seat;
  PICTURE::Cell other;
  Float part = 0.0f;
};

void draw(const Source &source, const Look &look, GFX::Pass &pass);

}  // namespace PIXELS::VIEWS::SURFACE
