// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.fill.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::FILL::Work;
namespace DRAFT = TOOLS::DRAFT;

void covered(Work &work) {
  const Mask found = SEARCH::done(work.search);
  Vector<Whole> touched;
  for (const auto &[tile, rows] : found.tiles) touched.push_back(tile);
  work.draft = DRAFT::begin(work.picture, {work.colour});
  DRAFT::cover(work.draft, found, touched);
  work.search = {};
  work.found = true;
}

auto laid(Work &work, Whole tiles) -> Flag {
  DRAFT::turn(work.draft, tiles, window(work.picture.size));
  if (DRAFT::owed(work.draft) > 0) return false;
  work.laid = count(work.draft.mask);
  work.edit = DRAFT::done(work.draft);
  work.draft = {};
  return work.made = true;
}

}  // namespace

auto PIXELS::TOOLS::FILL::turn(Work &work, Whole tiles) -> Flag {
  if (work.made) return true;
  if (!work.found) {
    if (!SEARCH::turn(work.search, tiles)) return false;
    ::covered(work);
  }
  return ::laid(work, tiles);
}
