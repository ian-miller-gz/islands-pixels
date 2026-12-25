// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "picture.stack.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto refused(const Picture &picture) -> Edit {
  return {.kind = STACKED, .before = picture, .after = picture};
}

auto aimed(const Picture &picture, Whole place) -> Whole {
  const Layer &gone = picture.layers[place];
  if (picture.aimed != gone.number) return picture.aimed;
  return picture.layers[place == 0 ? 1 : place - 1].number;
}

}  // namespace

auto PIXELS::PICTURE::STACK::added(const Picture &picture, const Layer &layer)
  -> Edit {
  if (picture.layers.size() >= MOST) return ::refused(picture);
  Picture after = picture;
  const Whole under =
    std::min(PICTURE::place(picture, picture.aimed), picture.layers.size() - 1);
  after.layers.insert(after.layers.begin() + Integer(under) + 1, layer);
  after.aimed = layer.number;
  after.next = std::max(picture.next, layer.number + 1);
  return edit(STACKED, picture, std::move(after));
}

auto PIXELS::PICTURE::STACK::removed(const Picture &picture, Whole layer)
  -> Edit {
  const Whole place = PICTURE::place(picture, layer);
  if (place == NONE || picture.layers.size() == 1) return ::refused(picture);
  if (picture.layers[place].facts.locked) return ::refused(picture);
  Picture after = picture;
  after.aimed = ::aimed(picture, place);
  after.layers.erase(after.layers.begin() + Integer(place));
  return edit(STACKED, picture, std::move(after));
}

auto PIXELS::PICTURE::STACK::beside(
  const Picture &picture, Whole layer, Integer up) -> Whole {
  const Whole place = PICTURE::place(picture, layer);
  if (place == NONE) return layer;
  const Integer last = Integer(picture.layers.size()) - 1;
  const Integer next = std::clamp<Integer>(Integer(place) + up, 0, last);
  return picture.layers[Whole(next)].number;
}

auto PIXELS::PICTURE::STACK::row(const Picture &picture, Whole layer) -> Whole {
  const Whole place = PICTURE::place(picture, layer);
  return place == NONE ? NONE : picture.layers.size() - 1 - place;
}

auto PIXELS::PICTURE::STACK::layer(const Picture &picture, Whole row) -> Whole {
  const Whole count = picture.layers.size();
  return row < count ? picture.layers[count - 1 - row].number : 0;
}
