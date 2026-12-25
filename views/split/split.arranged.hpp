// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "split.hpp"

namespace PIXELS::VIEWS::SPLIT {

struct Arrangement {
  Flag open = false;
  Float share = SHARE;
  STRING::Hot views[REGIONS] = {"", ""};
};

void arrange(const Arrangement &wanted);

auto filed(const String &view) -> Flag;

namespace GET {

auto arrangement() -> Arrangement;

}  // namespace GET

}  // namespace PIXELS::VIEWS::SPLIT
