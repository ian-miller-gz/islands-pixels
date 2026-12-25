// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "brush.hpp"

namespace PIXELS::VIEWS::BRUSH {

struct Stroke {
  Whole document = 0;
  TOOLS::Ink ink;
  TOOLS::BRUSH::Path path;
  Vector<VIEWPORT::Point> points;
  VIEWPORT::Point at;
  Flag straight = false, opened = false, released = false;
};

auto stroke() -> Stroke &;

}  // namespace PIXELS::VIEWS::BRUSH
