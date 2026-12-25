// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::TOOLS::PATTERN {

enum Kind { SMOOTH, BANDS, TWO, FOUR, EIGHT, ACROSS, DOWN, SLANT };

constexpr Whole KINDS = 8;
constexpr Whole SIDE = 8;

auto levels(Kind kind) -> Whole;

auto rank(Kind kind, Whole x, Whole y) -> Whole;

auto rows(Kind kind, Whole level) -> PICTURE::Rows;

}  // namespace PIXELS::TOOLS::PATTERN
