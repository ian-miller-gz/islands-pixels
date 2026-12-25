// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "shapes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SHAPES::Act;
using SHAPES::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "shapes.pull";
constexpr Whole DRAWN = 105;

auto opened(Act &now) -> Flag {
  if (now.opened) return true;
  const DRAFT::Answer answer = DRAFT::open(now.document, {.first = now.first});
  if (answer == DRAFT::REFUSED) now = {};
  return answer == DRAFT::OPEN && (now.opened = true);
}

void covered(Act &now) {
  if (now.laid && now.ends[0] == now.from && now.ends[1] == now.to) return;
  const PICTURE::Mask mask =
    SHAPES::mask(now, DOCUMENTS::GET::picture(now.document).size);
  Vector<Whole> touched = std::exchange(now.tiles, {});
  std::erase_if(touched, [&](Whole tile) { return mask.tiles.contains(tile); });
  for (const auto &[tile, rows] : mask.tiles) now.tiles.push_back(tile);
  touched.insert(touched.end(), now.tiles.begin(), now.tiles.end());
  DRAFT::cover(mask, touched);
  now.laid = true;
  now.ends[0] = now.from;
  now.ends[1] = now.to;
}

void turned() {
  Act &now = act();
  if (now.document == 0 || !::opened(now)) return;
  if (!DRAFT::GET::standing()) {
    const Flag held = !now.released;
    static_cast<void>(SHAPES::drop());
    return held ? static_cast<void>(PRESS::drop()) : void();
  }
  ::covered(now);
  if (!now.released) return;
  DRAFT::land();
  now = {};
}

void told(const DOCUMENTS::Told &told) {
  if (told.edit.kind != PICTURE::FRAMED || told.document != act().document)
    return;
  const Integer sign = told.way == DOCUMENTS::UNDONE ? 1 : -1;
  for (PICTURE::Cell *end : {&act().from, &act().to}) {
    end->x += sign * told.edit.corner.x;
    end->y += sign * told.edit.corner.y;
  }
}

void closed(Whole document) {
  if (document == act().document) static_cast<void>(SHAPES::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::DRAWN, .turn = ::turned}) &&
  DOCUMENTS::offer({.name = ::NAME, .told = ::told, .closed = ::closed});

}  // namespace
