// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "picture.edit.hpp"
#include "picture.piece.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto held(const Picture &picture, Whole number) -> const Layer * {
  const Whole found = place(picture, number);
  return found == NONE ? nullptr : &picture.layers[found];
}

auto drawn(const Layer &layer) -> Vector<Whole> {
  Vector<Whole> drawn;
  for (Whole tile = 0; tile < tiles(layer.tiles.size); ++tile)
    if (at(layer.tiles, tile)) drawn.push_back(tile);
  return drawn;
}

auto differing(const Tiles &one, const Tiles &other) -> Vector<Whole> {
  Vector<Whole> differing;
  if (one.table == other.table) return differing;
  for (Whole tile = 0; tile < tiles(one.size); ++tile)
    if (at(one, tile) != at(other, tile)) differing.push_back(tile);
  return differing;
}

auto changed(const Layer *before, const Layer *after) -> Vector<Whole> {
  if (before == nullptr) return ::drawn(*after);
  if (after == nullptr) return ::drawn(*before);
  if (before->tiles.size != after->tiles.size) return ::drawn(*after);
  if (before->facts.shown == after->facts.shown)
    return ::differing(before->tiles, after->tiles);
  Vector<Whole> both = ::drawn(*before), other = ::drawn(*after);
  both.insert(both.end(), other.begin(), other.end());
  return both;
}

void covered(const Picture &picture, Whole layer, Vector<Whole> &tiles) {
  if (!picture.piece || picture.piece->layer != layer) return;
  const Vector<Whole> reached = PIECE::reached(*picture.piece, picture.size);
  tiles.insert(tiles.end(), reached.begin(), reached.end());
}

}  // namespace

auto PIXELS::PICTURE::touched(const Picture &before, const Picture &after)
  -> Vector<Touch> {
  Vector<Whole> numbers;
  for (const Layer &layer : before.layers) numbers.push_back(layer.number);
  for (const Layer &layer : after.layers)
    if (place(before, layer.number) == NONE) numbers.push_back(layer.number);
  Vector<Touch> touches;
  for (const Whole number : numbers) {
    Vector<Whole> tiles =
      ::changed(::held(before, number), ::held(after, number));
    if (before.piece != after.piece) {
      ::covered(before, number, tiles);
      ::covered(after, number, tiles);
    }
    std::ranges::sort(tiles);
    const auto twice = std::ranges::unique(tiles);
    tiles.erase(twice.begin(), twice.end());
    if (!tiles.empty()) touches.push_back({number, std::move(tiles)});
  }
  return touches;
}
