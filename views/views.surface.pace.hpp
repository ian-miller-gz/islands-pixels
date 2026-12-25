// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::SURFACE {

struct Pace {
  Flag trial = false;
  Whole live = 0;
};

auto pace(Whole document) -> Pace;

struct Told {
  Whole late = 0;
  Whole faded = 0;
};

auto told() -> Told &;

}  // namespace PIXELS::VIEWS::SURFACE
