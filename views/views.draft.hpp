// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PIXELS::VIEWS::DRAFT {

constexpr Whole SHARE = 16;
constexpr Whole ALL = PICTURE::TILES;

enum Answer { OPEN, WAIT, REFUSED };

auto open(Whole document, const TOOLS::Ink &ink, Whole share = SHARE) -> Answer;

void cover(const PICTURE::Mask &mask, const Vector<Whole> &touched);

void grade(const TOOLS::GRADIENT::Ramp &ramp);

void land();

void drop();

struct Told {
  Whole laid = 0;
  Whole touched = 0;
  Whole uploads = 0;
  Flag same = true;
};

namespace GET {

auto standing() -> Flag;

auto owed() -> Whole;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::DRAFT
