// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "views.ants.hpp"

namespace PIXELS::VIEWS::ANTS {

constexpr Whole SLOTS = LOOSE + 1;

struct Line {
  PICTURE::Selection mask;
  GFX::Handle texture = GFX::NONE;
  PICTURE::Cell at;
  Flag shown = false;
};

auto lines() -> Map<Whole, std::array<Line, SLOTS>> &;

auto carry(Line &line, const PICTURE::Selection &mask) -> Whole;

}  // namespace PIXELS::VIEWS::ANTS
