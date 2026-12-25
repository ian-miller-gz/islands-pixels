// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.wand.hpp"

#include <utility>

#include "../composite.hpp"

using namespace PIXELS::PICTURE;

auto PIXELS::TOOLS::WAND::begin(
  const Picture &picture, Cell at, const Choice &choice) -> Work {
  const auto &[tolerance, every, corners, shown] = choice;
  Work work;
  work.found.size = picture.size;
  work.search = SEARCH::begin(
    picture.size, COMPOSITE::reader(picture, shown), at,
    {tolerance, every, corners}, nullptr);
  return work;
}

auto PIXELS::TOOLS::WAND::turn(Work &work, Whole tiles) -> Flag {
  if (work.made) return true;
  if (!SEARCH::turn(work.search, tiles)) return false;
  work.found = SEARCH::done(work.search);
  work.search = {};
  return work.made = true;
}

auto PIXELS::TOOLS::WAND::done(Work &work) -> Mask {
  return std::move(work.found);
}
