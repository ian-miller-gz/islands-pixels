// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::SHAPES {

struct Act {
  Whole document = 0;
  STRING::Hot tool = "";
  Choice choice;
  PICTURE::Colour first;
  PICTURE::Cell from, to;
  Flag opened = false, released = false;
  Flag laid = false;
  PICTURE::Cell ends[2];
  Vector<Whole> tiles;
};

auto act() -> Act &;

auto drop() -> Flag;

auto extent(const Act &act) -> TOOLS::SHAPE::Box;

auto mask(const Act &act, PICTURE::Size size) -> PICTURE::Mask;

}  // namespace PIXELS::VIEWS::SHAPES
