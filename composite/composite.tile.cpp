// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>

#include "composite.sheet.hpp"
#include "composite.solid.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using COMPOSITE::Sheet;
using COMPOSITE::Stack;

auto covers(const Sheet &sheet) -> Flag {
  return sheet.blend == NORMAL && sheet.opacity == PALETTE::WHOLE &&
         sheet.tile->front().alpha == PALETTE::WHOLE &&
         COMPOSITE::MIXES::solid(*sheet.tile);
}

auto lowest(const Stack &stack) -> Whole {
  for (Whole place = stack.size() - 1; place > 0; --place)
    if (::covers(stack[place])) return place;
  return 0;
}

auto clear(const Pixels &pixels) -> Flag {
  return std::ranges::all_of(
    pixels, [](const Colour &colour) { return colour.alpha == 0; });
}

}  // namespace

auto PIXELS::COMPOSITE::own(
  const Picture &picture, const Layer &layer, Whole tile) -> Tile {
  const Tile &held = at(layer.tiles, tile);
  if (!picture.piece || picture.piece->layer != layer.number) return held;
  return PIECE::laid(held, *picture.piece, picture.size, tile);
}

auto PIXELS::COMPOSITE::stack(
  const Picture &picture, Whole tile, const Run &run) -> Stack {
  Stack stack;
  const Whole most = picture.layers.size(), first = std::min(run.from, most);
  const Whole last = first + std::min(run.count, most - first);
  for (Whole place = first; place < last; ++place) {
    const Layer &layer = picture.layers[place];
    if (!layer.facts.shown || layer.facts.opacity == 0) continue;
    if (Tile held = own(picture, layer, tile))
      stack.push_back(
        {std::move(held), layer.facts.opacity, layer.facts.blend});
  }
  return stack;
}

auto PIXELS::COMPOSITE::laid(const Stack &stack) -> Tile {
  if (stack.empty()) return nullptr;
  const Whole from = ::lowest(stack);
  const Flag whole = stack[from].opacity == PALETTE::WHOLE;
  if (whole && from + 1 == stack.size()) return stack[from].tile;
  auto made = whole ? std::make_shared<Pixels>(*stack[from].tile)
                    : std::make_shared<Pixels>();
  for (Whole place = whole ? from + 1 : from; place < stack.size(); ++place)
    lay(*made, stack[place]);
  return ::clear(*made) ? nullptr : Tile(std::move(made));
}

auto PIXELS::COMPOSITE::tile(const Picture &picture, Whole tile, const Run &run)
  -> Tile {
  return laid(stack(picture, tile, run));
}
