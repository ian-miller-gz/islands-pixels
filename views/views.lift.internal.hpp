// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "views.lift.hpp"

namespace PIXELS::VIEWS::LIFT {

constexpr STRING::Hot NAME = "lift";

struct Held {
  Whole document = 0;
  TOOLS::MOVE::Lift lift;
  PICTURE::Picture before;
  PICTURE::Picture shown;
  Piece first, lying;
  Flag lifted = false;
  Flag picked = false;
  Flag stale = true;
  Flag landing = false;
  Flag landed = false;
  std::shared_ptr<TOOLS::MOVE::Work> work;
};

auto held() -> Held &;

void lift();

void halt(const Held &last);

void place();

void finish();

}  // namespace PIXELS::VIEWS::LIFT
