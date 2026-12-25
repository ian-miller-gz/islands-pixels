// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.join.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using namespace PIXELS::COMPOSITE::JOIN;

auto plain(const Layer &layer) -> Flag {
  return layer.facts.opacity == PALETTE::WHOLE && layer.facts.blend == NORMAL;
}

auto barred(const Layer &layer) -> Answer {
  if (!layer.facts.shown) return {HIDDEN, layer.number, {}};
  if (layer.facts.locked) return {LOCKED, layer.number, {}};
  return {};
}

}  // namespace

auto PIXELS::COMPOSITE::JOIN::down(const Picture &picture, Whole layer)
  -> Answer {
  const Whole found = place(picture, layer);
  if (found == PIXELS::NONE || found == 0) return {.refusal = NOTHING};
  const Layer &over = picture.layers[found], &under = picture.layers[found - 1];
  for (const Layer *one : {&over, &under})
    if (Answer answer = ::barred(*one); answer.refusal != NONE) return answer;
  return {.layers = {under.number, over.number}};
}

auto PIXELS::COMPOSITE::JOIN::flat(const Picture &picture) -> Answer {
  Answer answer;
  const Layer *locked = nullptr;
  for (const Layer &layer : picture.layers) {
    if (!layer.facts.shown) continue;
    if (locked == nullptr && layer.facts.locked) locked = &layer;
    answer.layers.push_back(layer.number);
  }
  if (
    answer.layers.empty() ||
    (answer.layers.size() == 1 &&
     ::plain(PICTURE::layer(picture, answer.layers.front()))))
    return {.refusal = NOTHING};
  return locked == nullptr ? answer : ::barred(*locked);
}
