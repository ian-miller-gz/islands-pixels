// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../cartridge.hpp"
#include "../views.face.hpp"
#include "raised.hpp"

namespace PIXELS::VIEWS::RAISED {

constexpr STRING::Hot PLATE = "raised";

struct Raiser {
  String page, id;
  Control control;
};

struct Hung {
  Raiser at;
  Seat seat = BESIDE;
  ROOM::Box box;
  Whole born = 0;
};

struct Press {
  Flag stands = false;
  GUI::Position at;
};

struct Standing {
  STRING::Hot name = "";
  Hung hung;
  Flag pulled = false;
  Flag leaves = false;
  String title;
};

auto state() -> Standing &;

auto window() -> const Window *;

auto leave(Leaving how) -> Flag;

void settle();

void pull();

void drive(const Press &press);

void hang(Hung &hung, const Control &at, Seat seat);

void hang(Hung &hung, Float wide, Float deep);

auto outside(const Hung &hung, const Press &press) -> Flag;

auto box(const Control &control) -> ROOM::Box;

auto holds(const ROOM::Box &box, GUI::Position at) -> Flag;

auto room() -> ROOM::Box;

void close();

void press(GUI::Handle page, STRING::Hot button);

}  // namespace PIXELS::VIEWS::RAISED
