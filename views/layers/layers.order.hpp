// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.internal.hpp"

namespace PIXELS::VIEWS::LAYERS {

constexpr STRING::Hot RISE = "Move up", SINK = "Move down";

enum Way { UP, DOWN, TOP, BOTTOM };

auto moves(Whole document, Way way) -> Flag;

void move(Whole document, Way way);

struct Carried {
  Whole layer = 0;
  Flag copy = false;
};
auto carried() -> Carried;

auto lifted(Whole layer) -> Flag;

}  // namespace PIXELS::VIEWS::LAYERS
