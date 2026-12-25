// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.hpp"

namespace PIXELS::TOOLS::DRAFT {

struct Draft {
  PICTURE::Picture before, drawn;
  Ink ink;
  PICTURE::Tile laid;
  Flag solid = false;
  PICTURE::Mask mask;
  Vector<Whole> stale;
  Vector<Flag> awaited;
};

auto begin(const PICTURE::Picture &picture, const Ink &ink) -> Draft;

void cover(
  Draft &draft, const PICTURE::Mask &mask, const Vector<Whole> &touched);

void grade(Draft &draft, const GRADIENT::Ramp &ramp);

auto turn(Draft &draft, Whole tiles, const PICTURE::Window &view)
  -> Vector<Whole>;

auto owed(const Draft &draft) -> Whole;

auto done(Draft &draft) -> PICTURE::Edit;

}  // namespace PIXELS::TOOLS::DRAFT
