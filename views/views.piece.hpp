// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::VIEWS::PIECE {

enum Answer { LAID, WAIT, REFUSED };

auto lay(Whole document, const PICTURE::Piece &piece) -> Answer;

auto land(Whole document) -> Flag;

auto back(Whole document) -> Flag;

void hold(Whole document, const PICTURE::Piece &piece);

struct Told {
  Whole frames = 0;
  Float seconds = 0.0f;
};

namespace GET {

auto standing(Whole document) -> Flag;

auto moved(Whole document) -> Flag;

auto idle(Whole document) -> Flag;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::PIECE
