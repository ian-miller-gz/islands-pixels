// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.roster.hpp"
#include "../viewport.hpp"

namespace PIXELS::VIEWS::OUTLINE::TIP {

auto veil(auto (*asked)(Whole document)->Flag) -> Flag;

struct Drawn {
  Flag shown = false;
  VIEWPORT::Cell at;
  ROSTER::Tip tip;
  Whole step = 0;
  Whole dark = 0, light = 0;
};

namespace GET {

auto drawn(Whole region) -> const Drawn &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::OUTLINE::TIP
