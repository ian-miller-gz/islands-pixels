// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "move.hpp"

namespace PIXELS::VIEWS::MOVE {

struct Pulled {
  PRESS::Pull press;
  PICTURE::Cell from;
  Flag straight = false;
  Flag opened = false;
};

auto pull() -> Pulled &;

auto drop() -> Flag;

}  // namespace PIXELS::VIEWS::MOVE
