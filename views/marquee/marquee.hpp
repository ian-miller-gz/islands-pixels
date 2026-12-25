// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::MARQUEE {

namespace SELECT = TOOLS::SELECT;

constexpr STRING::Hot BOX = "marquee", ELLIPSE = "elliptical", LASSO = "lasso";

using Work = std::shared_ptr<PICTURE::ENCLOSED::Work>;

struct Act {
  Whole document = 0;
  STRING::Hot tool = "";
  SELECT::Rule rule;
  SELECT::Join join = SELECT::NEW;
  PICTURE::Cell from, to;
  SELECT::Path path;
  Flag landed = false;
  Flag opened = false, dragged = false, released = false;
  Flag stale = true;
  Work work;
  PICTURE::Selection made;
};

auto act() -> Act &;

auto drop() -> Flag;

void begin(const PRESS::Pull &pull);

void still(const PRESS::Pull &pull);

auto hand() -> STRING::Hot;

auto rule(STRING::Hot tool) -> SELECT::Rule &;

auto boxed(STRING::Hot tool) -> Flag;

auto meant(const Act &act) -> Flag;

auto extent(const Act &act) -> SELECT::Box;

void enclose(Act &act);

}  // namespace PIXELS::VIEWS::MARQUEE
