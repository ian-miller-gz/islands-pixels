// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "picture.stack.hpp"

namespace {
using namespace PIXELS;

auto near(Whole value, Whole by) -> Whole { return (value + by / 2) / by; }

}  // namespace

auto PIXELS::PICTURE::STACK::changed(
  const Picture &picture, const Vector<Change> &changes) -> Edit {
  Picture after = picture;
  for (const auto &[layer, facts] : changes)
    if (const Whole place = PICTURE::place(after, layer); place != NONE)
      after.layers[place].facts = facts;
  return edit(STACKED, picture, std::move(after));
}

auto PIXELS::PICTURE::STACK::alone(const Picture &picture, Whole layer)
  -> Vector<Change> {
  Vector<Change> changes;
  for (const auto &[number, facts, tiles] : picture.layers) {
    if (facts.shown == (number == layer)) continue;
    changes.push_back({number, facts});
    changes.back().facts.shown = !facts.shown;
  }
  return changes;
}

auto PIXELS::PICTURE::STACK::kept(Whole percent) -> Channel {
  return Channel(::near(percent * PALETTE::WHOLE, FULL));
}

auto PIXELS::PICTURE::STACK::percent(Channel opacity) -> Whole {
  return ::near(opacity * FULL, PALETTE::WHOLE);
}
