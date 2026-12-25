// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.gradient.hpp"

namespace PIXELS::TOOLS {

struct Ink {
  PICTURE::Colour first;
  Flag erase = false;
  PICTURE::Colour second;
  PICTURE::Rows pattern = PICTURE::FULL;
  Flag both = false;
  GRADIENT::Ramp ramp;
};

}  // namespace PIXELS::TOOLS
