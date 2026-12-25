// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::MOVE {

using PICTURE::Piece;
namespace MOVING = TOOLS::MOVE;

constexpr STRING::Hot NAME = "move";
constexpr STRING::Hot AREA = "Select";

struct Choice {
  Flag outline = false, cover = false;
};

auto choice() -> Choice &;

auto handed() -> Flag;

auto lift(Flag copy) -> MOVING::Lift;

auto able(Whole document) -> Flag;

auto nudge(PICTURE::Cell by) -> Flag;

void settle();

void turn(MOVING::Turn turn);

}  // namespace PIXELS::VIEWS::MOVE
