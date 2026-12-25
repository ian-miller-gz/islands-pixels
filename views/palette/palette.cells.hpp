// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.internal.hpp"

namespace PIXELS::VIEWS::PALETTE {

struct Shown {
  GUI::Handle page = GUI::NONE;
  Whole generation = 0, document = 0;
  Whole first = NONE, second = NONE;
  Whole lifted = NONE;
  Flag carried = false;
  Whole top = 0, window = 0;
  PIXELS::PALETTE::Palette palette;
  auto operator==(const Shown &) const -> Flag = default;
};

auto written(const Shown &shown) -> Flag;

}  // namespace PIXELS::VIEWS::PALETTE
