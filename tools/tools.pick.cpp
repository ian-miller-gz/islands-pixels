// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.pick.hpp"

auto PIXELS::TOOLS::PICK::picks(Flag held, Flag alt, Flag draws) -> Flag {
  return held || (alt && draws);
}
