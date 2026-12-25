// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "../../views.hpp"

namespace PIXELS::VIEWS::RECOLOUR {

enum Stage { OWED, READING, FOUND, LANDING };

struct Moment {
  Whole frame = 0;
  Float seconds = 0.0f;
};
auto now() -> Moment;

struct Act {
  Whole document = 0, swatch = 0;
  PIXELS::PALETTE::Swatch first, last;
  Stage stage = OWED;
  Flag on = true;
  Flag closing = false;
  Moment since, until;
  std::shared_ptr<TOOLS::RECOLOUR::Found> found;
  TOOLS::RECOLOUR::Trial trial;
};
using Held = std::shared_ptr<Act>;

auto acts() -> Vector<Held> &;

auto raised() -> Held;

auto wears(const Act &act) -> Flag;

auto vain(const Act &act) -> Flag;

void find(const Held &act);

void show(Act &act);

void land(const Held &act);

void again(Act &act);

void forget(const Held &act);

void row();

auto spent(const Moment &since) -> Spent;

struct Times {
  Spent found, landed;
};
auto times() -> Times &;

}  // namespace PIXELS::VIEWS::RECOLOUR
