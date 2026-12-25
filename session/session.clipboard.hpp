// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PIXELS::SESSION::CLIPBOARD {

void keep(TOOLS::CLIP::Clip clip);

namespace GET {

auto held() -> Flag;

auto clip() -> const TOOLS::CLIP::Clip &;

}  // namespace GET

}  // namespace PIXELS::SESSION::CLIPBOARD
