// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include <island/graphics/text/text.hpp>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "layers.order.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::LAYERS::THUMBS;
using SURFACE::Rectangle;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Float WEST = 48.0f, NORTH = 1.0f, SQUARE = 4.0f;
constexpr Float FAINT = 0.4f;

void told(const DOCUMENTS::Told &told) {
  for (const auto &[layer, tiles] : told.touched)
    if (const Whole at = found(told.document, layer); at != NONE)
      store().slots[at].owed.insert(tiles.begin(), tiles.end());
}

void closed(Whole document) {
  for (Slot &slot : store().slots)
    if (slot.document == document) slot = {};
}

auto squared(const GFX::Viewport &viewport) -> Rectangle {
  return {
    std::round(viewport.x), std::round(viewport.y), std::round(viewport.w),
    std::round(viewport.h)};
}

auto listed(GUI::Handle page) -> ROOM::Box {
  const ROOM::Box panel = COLUMN::GET::layers();
  const GUI::Position at = GUI::GET::position(page, LAYERS::LIST);
  const GUI::Extent size = GUI::GET::measured(page, LAYERS::LIST);
  return {panel.x + at.x, panel.y + at.y, size.w, size.h};
}

void laid(
  const Slot &slot, Whole at, const Rectangle &room, const Rectangle &crop,
  GFX::Pass &pass) {
  const auto [w, h] = COMPOSITE::THUMB::fit(slot.size, store().side);
  const PICTURE::Cell from = corner(at);
  const Float side = Float(store().side);
  PLATE::lay(
    store().plate,
    {.from = {Float(from.x), Float(from.y), Float(w), Float(h)},
     .to =
       {room.x + std::floor((side - Float(w)) / 2),
        room.y + std::floor((side - Float(h)) / 2), Float(w), Float(h)},
     .crop = crop,
     .strength = LAYERS::lifted(slot.layer) ? ::FAINT : 1.0f,
     .square = std::round(::SQUARE * GFX::TEXT::GET::scale())},
    pass);
}

const Flag filed = DOCUMENTS::offer(
  {.name = "layers.thumbs", .told = ::told, .closed = ::closed});

}  // namespace

void PIXELS::VIEWS::LAYERS::thumbed(GFX::Pass &pass) {
  const GUI::Handle page = GET::page();
  const ROOM::Box list = ::listed(page);
  const Float step = GUI::GET::pitch(page, LIST) + GUI::GET::pad(page, LIST);
  Float down = list.y + ::NORTH;
  for (const Whole layer : showing()) {
    const Whole at = found(DOCUMENTS::GET::front(), layer);
    const Rectangle room = ::squared(
      ROOM::placed({list.x + ::WEST, down, THUMBS::SIDE, THUMBS::SIDE}));
    if (at != NONE)
      ::laid(store().slots[at], at, room, ::squared(ROOM::placed(list)), pass);
    down += step;
  }
}
