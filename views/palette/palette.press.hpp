// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.internal.hpp"

namespace PIXELS::VIEWS::PALETTE {

struct Route {
  Whole document = 0, swatch = NONE;
  String id;
  GUI::Position from;
  Flag copy = false, travelled = false, deaf = false;
};

auto route() -> Route &;

void carry(GUI::Handle page, Flag closed);

auto drop() -> Flag;

}  // namespace PIXELS::VIEWS::PALETTE
