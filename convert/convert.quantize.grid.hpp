// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../palette.hpp"

namespace PIXELS::CONVERT::QUANTIZE {

struct Grid {
  Vector<PALETTE::OKLAB::Lab> labs;
  Vector<Vector<PALETTE::Channel>> boxes;
};

auto grid(Vector<PALETTE::OKLAB::Lab> labs) -> Grid;

auto nearest(Grid &grid, const PALETTE::OKLAB::Lab &lab) -> Whole;

using Places = std::array<Word, PALETTE::OKLAB::LANES>;

auto nearest(Grid &grid, const PALETTE::OKLAB::Labs &labs) -> Places;

}  // namespace PIXELS::CONVERT::QUANTIZE
