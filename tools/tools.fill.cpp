// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.fill.hpp"

#include <utility>

#include "../composite.hpp"

using namespace PIXELS::PICTURE;

namespace {
using namespace PIXELS;
using TOOLS::FILL::Choice;

auto idle(const Picture &picture, Cell at, const Choice &choice, Colour colour)
  -> Flag {
  if (colour.alpha == 0) return true;
  return colour.alpha == PALETTE::WHOLE && choice.tolerance == 0 &&
         !choice.shown && COMPOSITE::aimed(picture, at) == colour;
}

}  // namespace

auto PIXELS::TOOLS::FILL::begin(
  const Picture &picture, Cell at, const Choice &choice, Colour colour)
  -> Work {
  Work work;
  work.picture = picture;
  work.colour = colour;
  work.made = ::idle(picture, at, choice, colour);
  work.edit = {LAID, picture, picture};
  work.search = SEARCH::begin(
    picture.size, COMPOSITE::reader(picture, choice.shown), at,
    {choice.tolerance, choice.every, choice.corners}, picture.selection);
  return work;
}

auto PIXELS::TOOLS::FILL::done(Work &work) -> Edit {
  return std::move(work.edit);
}
