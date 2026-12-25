// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "../cartridge.hpp"
#include "../palette.hpp"

namespace PIXELS::CONVERT::COLOURS {

constexpr Whole FEW = 16384;
constexpr Whole MANY = NONE;

struct Tally {
  Word colour = 0;
  Whole count = 0;
};

struct Cell {
  std::uint64_t red = 0, green = 0, blue = 0;
  Whole count = 0;
};

struct Colours {
  Vector<Tally> table;
  Whole met = 0;
  Vector<Cell> cells;
};

struct Worn {
  PALETTE::LIGHT::Light light;
  Whole count = 0;
};

void add(Colours &colours, PALETTE::Colour colour, Whole count = 1);

void add(Colours &colours, const PALETTE::Colour *pixels, Whole count);

auto count(const Colours &colours) -> Whole;

auto listed(const Colours &colours) -> Vector<Worn>;

}  // namespace PIXELS::CONVERT::COLOURS
