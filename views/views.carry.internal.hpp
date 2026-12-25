// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.carry.hpp"

namespace PIXELS::VIEWS::CARRY {

auto slots(const Rack &rack, Whole first) -> Vector<TOOLS::CARRY::Slot>;

auto followed(
  const Rack &rack, TOOLS::CARRY::Pace &pace, TOOLS::CARRY::Point at) -> Whole;

}  // namespace PIXELS::VIEWS::CARRY
