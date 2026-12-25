// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PIXELS::VIEWS::GRADIENT {

constexpr STRING::Hot NAME = "gradient";
using Choice = TOOLS::GRADIENT::Choice;

void choose(const Choice &choice);

struct Told {
  TOOLS::GRADIENT::Ends ends;
  Flag stands = false;
  Whole frames = 0;
  Float seconds = 0.0f;
};

struct Guide {
  Flag shown = false;
  TOOLS::GRADIENT::Ends ends;
};

namespace GET {

auto guide(Whole region) -> const Guide &;

auto choice() -> const Choice &;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::GRADIENT
