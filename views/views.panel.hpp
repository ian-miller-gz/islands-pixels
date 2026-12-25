// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PIXELS::VIEWS::PANEL {

constexpr STRING::Hot PAGE = "tools";
constexpr STRING::Hot PLATE = "tools.panel";

struct Place {
  Flag docked = true;
  PIXELS::TOOLS::PANEL::Spot spot = PIXELS::TOOLS::PANEL::FIRST;
};

void stand(const Place &place);

namespace GET {

auto place() -> const Place &;

auto options() -> Float;

}  // namespace GET

}  // namespace PIXELS::VIEWS::PANEL
