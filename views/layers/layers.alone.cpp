// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using PICTURE::STACK::Change;

struct Before {
  Whole layer = 0;
  Vector<Whole> hidden;
};
Map<Whole, Before> kept;

auto hidden(const PICTURE::Picture &picture) -> Vector<Whole> {
  Vector<Whole> hidden;
  for (const PICTURE::Layer &layer : picture.layers)
    if (!layer.facts.shown) hidden.push_back(layer.number);
  return hidden;
}

auto turning(const PICTURE::Picture &picture, const Vector<Whole> &hidden)
  -> Vector<Change> {
  Vector<Change> changes;
  for (const PICTURE::Layer &layer : picture.layers) {
    const Flag shown = !std::ranges::contains(hidden, layer.number);
    if (layer.facts.shown == shown) continue;
    changes.push_back({layer.number, layer.facts});
    changes.back().facts.shown = shown;
  }
  return changes;
}

const Flag filed = SESSION::DOCUMENTS::offer(
  {.name = "layers.alone",
   .closed = [](Whole document) { ::kept.erase(document); }});

}  // namespace

auto PIXELS::VIEWS::LAYERS::alone(
  Whole document, const PICTURE::Picture &picture, Whole layer)
  -> Vector<Change> {
  const Vector<Change> changes = PICTURE::STACK::alone(picture, layer);
  Before &before = ::kept[document];
  if (changes.empty())
    return ::turning(
      picture, before.layer == layer ? before.hidden : Vector<Whole>{});
  before = {layer, ::hidden(picture)};
  return changes;
}
