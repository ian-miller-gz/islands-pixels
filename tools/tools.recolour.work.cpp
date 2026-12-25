// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "tools.recolour.hpp"

using namespace PIXELS::PICTURE;

auto PIXELS::TOOLS::RECOLOUR::begin(
  Trial trial, Colour colour, PALETTE::Palette after) -> Work {
  return {std::move(trial), colour, std::move(after), {}};
}

auto PIXELS::TOOLS::RECOLOUR::turn(Work &work, Whole tiles) -> Flag {
  if (!turn(work.trial, work.colour, {}, tiles)) return false;
  Picture after = std::exchange(work.trial.picture, {});
  after.palette = std::move(work.after);
  work.edit = PICTURE::edit(LAID, work.trial.found->picture, std::move(after));
  return true;
}

auto PIXELS::TOOLS::RECOLOUR::done(Work &work) -> Edit {
  return std::move(work.edit);
}
