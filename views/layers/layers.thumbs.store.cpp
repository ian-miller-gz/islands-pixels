// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.thumbs.hpp"

auto PIXELS::VIEWS::LAYERS::THUMBS::store() -> Store & {
  static Store now;
  return now;
}

auto PIXELS::VIEWS::LAYERS::THUMBS::found(Whole document, Whole layer)
  -> Whole {
  const auto &slots = store().slots;
  const auto at = std::ranges::find_if(slots, [=](const Slot &slot) {
    return layer != 0 && slot.document == document && slot.layer == layer;
  });
  return at == slots.end() ? NONE : Whole(at - slots.begin());
}

auto PIXELS::VIEWS::LAYERS::THUMBS::corner(Whole slot) -> PICTURE::Cell {
  const Whole side = store().side, across = WIDE / side;
  return {Integer(slot % across * side), Integer(slot / across * side)};
}

auto PIXELS::VIEWS::LAYERS::THUMBS::showing() -> Vector<Whole> {
  Vector<Whole> layers;
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (front == 0) return layers;
  const PICTURE::Picture &picture = SESSION::DOCUMENTS::GET::picture(front);
  const Whole first = GUI::GET::first(GET::page(), LIST);
  const Whole window = GUI::GET::window(GET::page(), LIST);
  const Whole last = std::min(first + window, picture.layers.size());
  for (Whole row = first; row < last; ++row)
    layers.push_back(PICTURE::STACK::layer(picture, row));
  return layers;
}
