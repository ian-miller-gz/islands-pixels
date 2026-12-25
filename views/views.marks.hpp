// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../palette.hpp"

namespace PIXELS::VIEWS::MARKS {

struct Mark {
  STRING::Hot name = "";
  STRING::Hot art = "";
};

auto offer(const Mark &mark) -> Flag;

struct Picture {
  STRING::Hot name = "";
  Whole w = 0, h = 0;
  auto (*texel)(Whole x, Whole y) -> PIXELS::PALETTE::Colour = nullptr;
};

auto offer(const Picture &picture) -> Flag;

void draw();

void bind();

}  // namespace PIXELS::VIEWS::MARKS
