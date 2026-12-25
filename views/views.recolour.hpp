// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PIXELS::VIEWS::RECOLOUR {

constexpr STRING::Hot NAME = "recolour";

struct Spent {
  Whole frames = 0;
  Float seconds = 0.0f;
};

struct Told {
  Flag stands = false;
  Flag on = false;
  Flag counted = false;
  Flag working = false;
  TOOLS::RECOLOUR::Count count;
  Spent found, landed;
};

void tell(const Told &told);

namespace GET {

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::RECOLOUR
