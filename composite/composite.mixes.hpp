// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <cstdint>

#include "../picture.hpp"

namespace PIXELS::COMPOSITE::MIXES {

constexpr Whole BYTE = PALETTE::WHOLE, PAIR = BYTE * BYTE;

using Part = std::uint32_t;

constexpr auto normal(Part top, Part) -> Part { return BYTE * top; }

constexpr auto multiply(Part top, Part under) -> Part { return top * under; }

constexpr auto screen(Part top, Part under) -> Part {
  return BYTE * (top + under) - top * under;
}

constexpr auto overlay(Part top, Part under) -> Part {
  const Part twice = 2 * under;
  return twice <= BYTE ? multiply(top, twice) : screen(top, twice - BYTE);
}

constexpr auto darken(Part top, Part under) -> Part {
  return BYTE * std::min(top, under);
}

constexpr auto lighten(Part top, Part under) -> Part {
  return BYTE * std::max(top, under);
}

}  // namespace PIXELS::COMPOSITE::MIXES
