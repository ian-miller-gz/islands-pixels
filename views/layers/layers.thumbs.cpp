// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/graphics/text/text.hpp>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::LAYERS::THUMBS;
using PICTURE::Tiles;
namespace THUMB = COMPOSITE::THUMB;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHARE = 64;

void begun(Slot &slot, const Tiles &tiles) {
  const Whole side = store().side;
  slot.size = tiles.size;
  slot.owed.clear();
  slot.cell.assign(side * side * sizeof(PICTURE::Colour), Byte{});
  slot.written = false;
  for (Whole tile = 0; tile < PICTURE::tiles(tiles.size); ++tile)
    if (PICTURE::at(tiles, tile)) slot.owed.insert(tile);
}

auto seated(Whole document, const PICTURE::Layer &layer) -> Slot & {
  auto &slots = store().slots;
  Whole at = found(document, layer.number);
  const Flag known = at != NONE;
  if (!known)
    at =
      Whole(std::ranges::min_element(slots, {}, &Slot::seen) - slots.begin());
  Slot &slot = slots[at];
  if (!known || slot.size != layer.tiles.size) {
    slot.document = document;
    slot.layer = layer.number;
    ::begun(slot, layer.tiles);
  }
  slot.seen = store().turn;
  return slot;
}

auto made(Slot &slot, const PICTURE::Layer &layer) -> Whole {
  const Whole side = store().side;
  const THUMB::Part part = THUMB::part(slot.size, side, *slot.owed.begin());
  THUMB::lay(layer, slot.size, part, slot.cell, side);
  const Vector<Whole> read = THUMB::read(slot.size, side, part);
  for (const Whole tile : read)
    if (THUMB::part(slot.size, side, tile) == part) slot.owed.erase(tile);
  slot.written = false;
  return read.size();
}

void opened() {
  Store &now = store();
  const Whole side =
    Whole(std::lround(LAYERS::THUMBS::SIDE * GFX::TEXT::GET::scale()));
  if (now.plate == 0) now.plate = PLATE::create({WIDE, WIDE});
  if (now.side == side || side == 0) return;
  now.side = side;
  now.slots.assign((WIDE / side) * (WIDE / side), {});
}

}  // namespace

void PIXELS::VIEWS::LAYERS::thumbs() {
  const Whole document = DOCUMENTS::GET::front();
  ::opened();
  ++store().turn;
  if (document == 0 || *PRESS::GET::taker() != '\0') return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  Whole read = 0;
  for (const Whole number : showing()) {
    const PICTURE::Layer &layer = PICTURE::layer(picture, number);
    Slot &slot = ::seated(document, layer);
    while (!slot.owed.empty() && read < ::SHARE) read += ::made(slot, layer);
    if (slot.written) continue;
    const Whole at = Whole(&slot - store().slots.data());
    PLATE::write(
      store().plate, corner(at), {store().side, store().side}, slot.cell);
    slot.written = true;
  }
}
