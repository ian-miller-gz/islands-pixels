// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.selection.hpp"

namespace PIXELS::VIEWS::WAND {

constexpr STRING::Hot NAME = "wand";
using Choice = TOOLS::WAND::Choice;

void choose(const Choice &choice);

void press(Whole document, PICTURE::Cell at, SELECTION::Join join);

auto withdraw(Whole document) -> Flag;

struct Told {
  Whole frames = 0;
  Float seconds = 0.0f;
};

namespace GET {

auto choice() -> const Choice &;

auto working(Whole document) -> Flag;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::WAND
