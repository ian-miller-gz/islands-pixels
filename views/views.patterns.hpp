// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include <island/gui/gui.hpp>

#include "../tools.hpp"

namespace PIXELS::VIEWS::PATTERNS {

using Kind = TOOLS::PATTERN::Kind;

struct Row {
  STRING::Hot id = "";
  Flag smooth = false;
  STRING::Hot mark = "mark.pattern.1",
              tooltip = "pattern.1.tooltip";
};

auto turn(GUI::Handle page, const Row &row, Kind standing) -> Kind;

auto name(Kind kind) -> STRING::Hot;

auto named(const String &name) -> std::optional<Kind>;

auto half(Kind kind) -> Whole;

}  // namespace PIXELS::VIEWS::PATTERNS
