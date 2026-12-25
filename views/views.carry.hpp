// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

#include "../tools.hpp"

namespace PIXELS::VIEWS::CARRY {

struct Rack {
  GUI::Handle document = GUI::NONE;
  STRING::Hot list = "";
  STRING::Hot line = "";
  TOOLS::CARRY::Flow flow = TOOLS::CARRY::DOWN;
  Whole count = 0;
  Whole from = 0;
  Flag copy = false;
  Flag closed = false;
  STRING::Hot cell = "";
  Whole across = 1;
};

struct Drop {
  Whole gap = 0;
  Flag landed = false;
};

auto turn(const Rack &rack, GUI::Position from) -> Drop;

void drop();

namespace GET {

auto carrying() -> Flag;

auto gap() -> Whole;

auto lined() -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::CARRY
