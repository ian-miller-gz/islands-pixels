// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PIXELS::VIEWS::BRUSH {

constexpr STRING::Hot PENCIL = "pencil", WIDE = "brush", ERASER = "eraser";

constexpr TOOLS::PATTERN::Kind SOLID = TOOLS::PATTERN::BANDS;

struct Choice {
  PICTURE::Tip tip;
  Flag corner = false;
  TOOLS::PATTERN::Kind pattern = SOLID;
  Whole level = 1;
  Flag both = false;
};

void choose(const String &tool, const Choice &choice);

void share(Whole tiles);

namespace GET {

auto hand() -> STRING::Hot;

auto choice() -> const Choice &;

auto choice(const String &tool) -> const Choice &;

auto share() -> Whole;

}  // namespace GET

}  // namespace PIXELS::VIEWS::BRUSH
