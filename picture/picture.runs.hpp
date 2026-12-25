// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.mask.hpp"

namespace PIXELS::PICTURE {

struct Tip {
  Whole size = 1;
  Flag round = true;
};

struct Run {
  Cell from;
  Whole wide = 0;
};

auto runs(const Tip &tip) -> Vector<Run>;

auto rectangle(Cell from, Size size, const Window &window) -> Vector<Run>;

auto ellipse(Cell from, Size size, const Window &window) -> Vector<Run>;

auto line(Cell from, Cell to) -> Vector<Cell>;

auto put(Mask &mask, const Vector<Run> &runs, Cell at, Vector<Whole> &touched)
  -> Whole;

auto take(Mask &mask, const Vector<Run> &runs, Cell at, Vector<Whole> &touched)
  -> Whole;

auto enclosed(const Vector<Cell> &closed, Size size) -> Mask;

}  // namespace PIXELS::PICTURE
