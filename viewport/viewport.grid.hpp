// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "viewport.hpp"

namespace PIXELS::VIEWPORT::GRID {

constexpr Whole LEAST = 8;

struct Count {
  Whole across = 0, down = 0;
  auto operator==(const Count &) const -> Flag = default;
};

auto pixels(Whole step) -> Flag;

auto cells(const PICTURE::Lattice &cell, Whole step) -> Flag;

auto lines(Size picture, const PICTURE::Lattice &cell) -> Count;

auto held(PICTURE::Lattice cell) -> PICTURE::Lattice;

}  // namespace PIXELS::VIEWPORT::GRID
