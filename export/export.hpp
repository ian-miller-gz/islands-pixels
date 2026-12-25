// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::EXPORT {

constexpr Whole COLOURS = 256;

auto before(PICTURE::Colour one, PICTURE::Colour two) -> Flag;

auto plain(PICTURE::Colour colour) -> PICTURE::Colour;

auto counted(
  Vector<PICTURE::Colour> &colours, const Vector<PICTURE::Colour> &row) -> Flag;

}  // namespace PIXELS::EXPORT
