// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "composite.flat.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using COMPOSITE::Pile;
using COMPOSITE::Stack;

constexpr Whole ROOM = 1024;

auto flattened(Pile &pile, Stack sheets) -> const Stack & {
  if (pile.sheets == sheets) return pile.flat;
  pile.sheets = std::move(sheets);
  pile.flat = pile.sheets;
  if (pile.sheets.size() < 2) return pile.flat;
  pile.flat.clear();
  if (Tile laid = COMPOSITE::laid(pile.sheets))
    pile.flat.push_back({std::move(laid)});
  return pile.flat;
}

auto parted(Stack &stack) -> Stack {
  const auto from = std::find_if(
    stack.rbegin(), stack.rend(),
    [](const COMPOSITE::Sheet &sheet) { return sheet.blend != NORMAL; });
  Stack above(from.base(), stack.end());
  stack.erase(from.base(), stack.end());
  return above;
}

void add(Stack &stack, const Stack &more) {
  stack.insert(stack.end(), more.begin(), more.end());
}

}  // namespace

auto PIXELS::COMPOSITE::quick(Flat &flat, const Picture &picture, Whole tile)
  -> Tile {
  const Whole place = PICTURE::place(picture, picture.aimed);
  if (place == NONE) return COMPOSITE::tile(picture, tile);
  if (flat.tiles.size() >= ::ROOM && !flat.tiles.contains(tile))
    flat.tiles.clear();
  auto &[below, above] = flat.tiles[tile];
  Stack middle = stack(picture, tile, {.from = place + 1});
  Stack top = ::parted(middle);
  Stack sheets = ::flattened(below, stack(picture, tile, {0, place}));
  ::add(sheets, stack(picture, tile, {place, 1}));
  ::add(sheets, middle);
  ::add(sheets, ::flattened(above, std::move(top)));
  return laid(sheets);
}
