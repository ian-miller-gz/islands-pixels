// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "composite.changed.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using COMPOSITE::Layers;
using COMPOSITE::Middle;
using COMPOSITE::seen;

auto next(Layers layers, Whole place, Whole tile) -> Whole {
  while (place < layers.size() &&
         !(seen(layers[place]) && at(layers[place].tiles, tile)))
    ++place;
  return place;
}

auto differ(const Middle &middle, Whole tile) -> Flag {
  const auto &[before, after] = middle;
  for (Whole one = 0, other = 0;; ++one, ++other) {
    one = ::next(before, one, tile);
    other = ::next(after, other, tile);
    if (one == before.size() || other == after.size())
      return one != before.size() || other != after.size();
    const Layer &old = before[one], &now = after[other];
    if (
      at(old.tiles, tile) != at(now.tiles, tile) ||
      old.facts.opacity != now.facts.opacity ||
      old.facts.blend != now.facts.blend)
      return true;
  }
}

void covered(const Picture &picture, Layers layers, Vector<Flag> &marks) {
  if (
    !picture.piece ||
    std::ranges::find(layers, picture.piece->layer, &Layer::number) ==
      layers.end())
    return;
  for (const Whole tile : PIECE::reached(*picture.piece, picture.size))
    marks[tile] = true;
}

auto lone(const Middle &middle, Whole aimed) -> Flag {
  const auto &[before, after] = middle;
  return before.size() == 1 && after.size() == 1 &&
         after.front().number == aimed &&
         COMPOSITE::alike(before.front(), after.front());
}

}  // namespace

auto PIXELS::COMPOSITE::changed(const Picture &before, const Picture &after)
  -> Change {
  const Flag resized = before.size != after.size;
  const Middle middle = COMPOSITE::parted(before, after);
  Vector<Flag> marks(tiles(after.size), resized);
  if (!resized && !(middle.before.empty() && middle.after.empty())) {
    for (Whole tile = 0; tile < marks.size(); ++tile)
      marks[tile] = ::differ(middle, tile);
    ::covered(before, middle.before, marks);
    ::covered(after, middle.after, marks);
  }
  Change change;
  change.aimed = !resized && ::lone(middle, after.aimed);
  for (Whole tile = 0; tile < marks.size(); ++tile)
    if (marks[tile]) change.tiles.push_back(tile);
  return change;
}
