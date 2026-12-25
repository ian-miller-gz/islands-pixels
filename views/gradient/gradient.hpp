// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "../../tools.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::GRADIENT {

struct Act {
  Whole document = 0;
  TOOLS::GRADIENT::Ends ends, graded;
  Choice choice;
  PICTURE::Colour first, second;
  Flag opened = false, released = false;
  std::shared_ptr<PICTURE::SEARCH::Work> search;
  PICTURE::Mask mask;
  Vector<Whole> tiles;
  Flag known = false;
  Flag shown = false;
};

auto act() -> Act &;

auto sought() -> Flag;

auto drop() -> Flag;

}  // namespace PIXELS::VIEWS::GRADIENT
