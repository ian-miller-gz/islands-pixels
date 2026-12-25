// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PIXELS::VIEWS::FILL {

constexpr STRING::Hot NAME = "fill";
using Choice = TOOLS::FILL::Choice;

void choose(const Choice &choice);

void press(Whole document, PICTURE::Cell at, const Choice &choice);

auto withdraw() -> Flag;

struct Told {
  Whole laid = 0;
  Whole frames = 0;
  Float seconds = 0.0f;
};

namespace GET {

auto choice() -> const Choice &;

auto working(Whole document) -> Flag;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::FILL
