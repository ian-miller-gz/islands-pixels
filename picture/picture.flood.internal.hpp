// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.flood.hpp"

namespace PIXELS::PICTURE::FLOOD {

constexpr Whole ABOUT = 3;
using Halo = std::array<Rows, ABOUT * ABOUT>;

enum Place {
  NORTHWEST,
  NORTH,
  NORTHEAST,
  WEST,
  MIDDLE,
  EAST,
  SOUTHWEST,
  SOUTH,
  SOUTHEAST
};

auto grown(const Rows &seeds, const Rows &open, Flag corners) -> Rows;

auto halo(const Rows &rows, Flag corners) -> Halo;

}  // namespace PIXELS::PICTURE::FLOOD
