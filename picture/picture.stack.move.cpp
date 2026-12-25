// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "picture.stack.hpp"

auto PIXELS::PICTURE::STACK::moved(
  const Picture &picture, Whole layer, Whole row) -> Edit {
  const Whole place = PICTURE::place(picture, layer);
  Picture after = picture;
  if (place == NONE) return edit(STACKED, picture, std::move(after));
  const Whole last = after.layers.size() - 1;
  const auto from = after.layers.begin() + Integer(place);
  const auto to = after.layers.begin() + Integer(last - std::min(row, last));
  if (from < to)
    std::rotate(from, from + 1, to + 1);
  else
    std::rotate(to, from, from + 1);
  after.aimed = layer;
  return edit(STACKED, picture, std::move(after));
}

auto PIXELS::PICTURE::STACK::lent(
  const Picture &picture, Whole layer, Whole gap) -> Edit {
  Picture after = picture;
  const Whole count = picture.layers.size();
  if (count >= MOST || PICTURE::place(picture, layer) == NONE)
    return edit(STACKED, picture, std::move(after));
  Layer twin = STACK::twin(picture, layer);
  after.aimed = twin.number;
  after.next = std::max(picture.next, twin.number + 1);
  after.layers.insert(
    after.layers.begin() + Integer(count - std::min(gap, count)),
    std::move(twin));
  return edit(STACKED, picture, std::move(after));
}
