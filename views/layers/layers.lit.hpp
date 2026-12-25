// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.internal.hpp"

namespace PIXELS::VIEWS::LAYERS {

struct Lit {
  Whole document = 0, layer = 0;
  Flag lock = false;
  Float left = 0.0f;
};
auto lit() -> const Lit &;

void dimmed();

}  // namespace PIXELS::VIEWS::LAYERS
