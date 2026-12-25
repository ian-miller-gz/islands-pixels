// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.colours.hpp"

namespace PIXELS::CONVERT::COLOURS {

auto packed(PALETTE::Colour colour) -> Word;

auto unpacked(Word colour) -> PALETTE::Colour;

void fold(Colours &colours);

void gather(Colours &colours, PALETTE::Colour colour, Whole count);

auto means(const Colours &colours) -> Vector<Worn>;

}  // namespace PIXELS::CONVERT::COLOURS
