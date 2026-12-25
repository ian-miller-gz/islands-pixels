// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.pick.hpp"

#include <string_view>

#include "../tools.hpp"
#include "views.roster.hpp"

namespace {

Flag layered = false;

}  // namespace

void PIXELS::VIEWS::PICK::choose(Flag aimed) { ::layered = aimed; }

auto PIXELS::VIEWS::PICK::GET::aimed() -> Flag { return ::layered; }

auto PIXELS::VIEWS::PICK::GET::picks(Flag alt) -> Flag {
  const ROSTER::Tool &hand = ROSTER::GET::hand();
  return TOOLS::PICK::picks(
    std::string_view(hand.name) == NAME, alt, hand.picks);
}
