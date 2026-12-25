// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::PICK {

struct Pulling {
  Flag stands = false;
  Whole region = 0;
  VIEWPORT::Cell last;
  Flag window = false;
  COLOUR::Mark before;
  PIXELS::PALETTE::Colour old;
};

auto pulling() -> const Pulling &;

auto worn(const Pulling &pulling) -> PIXELS::PALETTE::Colour;

}  // namespace PIXELS::VIEWS::PICK
