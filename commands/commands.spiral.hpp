// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::COMMANDS {

struct Spiral {
  PICTURE::Cell middle, at;
  Float pitch = 1.0f, apart = 1.0f, turned = 0.0f;
};

auto spiral(PICTURE::Size size, Whole tip, Whole apart) -> Spiral;

auto next(Spiral &spiral) -> PICTURE::Cell;

}  // namespace PIXELS::COMMANDS
