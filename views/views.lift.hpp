// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../tools.hpp"

namespace PIXELS::VIEWS::LIFT {

constexpr Whole LIVE = 36;

using PICTURE::Piece;
using Change = std::function<Piece(Piece)>;

enum Answer { OPEN, WAIT, REFUSED };

auto open(Whole document, const TOOLS::MOVE::Lift &lift) -> Answer;

void show(const Piece &piece);

void land();

auto settle() -> Flag;

auto drop() -> Flag;

void act(Whole document, const TOOLS::MOVE::Lift &lift, const Change &change);

namespace GET {

auto standing() -> Flag;

auto first() -> const Piece &;

auto piece() -> const Piece &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::LIFT
