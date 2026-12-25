// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::LAYERS {

constexpr Whole LIVE = 25;

struct Told {
  STRING::Hot taker = "";
  Whole first = 0;
  Whole lit = 0;
  Flag lock = false;
  Whole carried = 0;
};

void tell(const Told &told);

namespace GET {

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::LAYERS
