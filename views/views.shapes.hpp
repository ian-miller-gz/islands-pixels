// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PIXELS::VIEWS::SHAPES {

constexpr STRING::Hot LINE = "line", RECTANGLE = "rectangle";
constexpr STRING::Hot ELLIPSE = "ellipse";

constexpr Whole MOST = TOOLS::BRUSH::MOST;

struct Choice {
  TOOLS::SHAPE::Pen pen;
  TOOLS::SHAPE::Rule rule;
};

void choose(const String &tool, const Choice &choice);

struct Told {
  STRING::Hot tool = RECTANGLE;
  TOOLS::SHAPE::Box extent;
  Flag stands = false;
  Whole frames = 0;
  Float seconds = 0.0f;
};

void tell(const Told &told);

namespace GET {

auto hand() -> STRING::Hot;

auto choice() -> const Choice &;

auto choice(const String &tool) -> const Choice &;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::SHAPES
