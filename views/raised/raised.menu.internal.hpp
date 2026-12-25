// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised.internal.hpp"
#include "raised.menu.hpp"

namespace PIXELS::VIEWS::MENU {

constexpr STRING::Hot PAGE = "menu";

struct Line {
  String text, key;
  Flag able = true, ticked = false;
  Flag begins = false;
  void (*act)() = nullptr;
};

struct Standing {
  STRING::Hot name = "";
  Flag filed = false;
  RAISED::Hung hung;
  Vector<Line> lines;
  Map<String, Whole> answers;
};

auto state() -> Standing &;

void settle();

auto lines(STRING::Hot menu) -> Vector<Line>;

auto size(const Vector<Line> &lines) -> GUI::Extent;

void lay(const Vector<Line> &lines, const ROOM::Box &box);

auto pressed() -> Whole;

auto turn(const RAISED::Press &press) -> Flag;

auto box() -> ROOM::Box;

}  // namespace PIXELS::VIEWS::MENU
