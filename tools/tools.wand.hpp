// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.fill.hpp"

namespace PIXELS::TOOLS::WAND {

using Choice = FILL::Choice;

struct Work {
  PICTURE::SEARCH::Work search;
  PICTURE::Mask found;
  Flag made = false;
};

auto begin(
  const PICTURE::Picture &picture, PICTURE::Cell at, const Choice &choice)
  -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(Work &work) -> PICTURE::Mask;

}  // namespace PIXELS::TOOLS::WAND
