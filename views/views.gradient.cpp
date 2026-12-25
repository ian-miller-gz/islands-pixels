// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.gradient.hpp"

#include <algorithm>

namespace {

PIXELS::VIEWS::GRADIENT::Choice chosen;

}  // namespace

void PIXELS::VIEWS::GRADIENT::choose(const Choice &choice) {
  ::chosen = choice;
  ::chosen.steps =
    std::clamp(choice.steps, TOOLS::GRADIENT::LEAST, TOOLS::GRADIENT::MOST);
}

auto PIXELS::VIEWS::GRADIENT::GET::choice() -> const Choice & {
  return ::chosen;
}
