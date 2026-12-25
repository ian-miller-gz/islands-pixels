// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../palette.hpp"

namespace PIXELS::SESSION::COLOURS {

void first(PALETTE::Colour colour);

void second(PALETTE::Colour colour);

void swap();

namespace GET {

auto first() -> PALETTE::Colour;

auto second() -> PALETTE::Colour;

}  // namespace GET

}  // namespace PIXELS::SESSION::COLOURS
