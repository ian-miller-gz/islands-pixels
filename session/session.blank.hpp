// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::SESSION::BLANK {

void size(PICTURE::Size size);

namespace GET {

auto size() -> PICTURE::Size;

}  // namespace GET

}  // namespace PIXELS::SESSION::BLANK
