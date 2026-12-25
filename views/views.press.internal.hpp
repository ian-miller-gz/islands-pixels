// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "views.press.hpp"

namespace PIXELS::VIEWS::PRESS {

struct Held {
  Flag stands = false;
  Taker taker;
  Pull pull;
  Flag fed = false;
};

auto held() -> Held &;

auto takers() -> const Vector<Taker> &;

void begin(const Pull &pull);

void turn(Pull pull);

auto kept(const Pull &pull) -> Flag;

auto placed(Whole region, GUI::Position place) -> VIEWPORT::Point;

}  // namespace PIXELS::VIEWS::PRESS
