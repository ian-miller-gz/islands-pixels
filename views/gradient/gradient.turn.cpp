// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../disk.hpp"
#include "../../session.hpp"
#include "gradient.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GRADIENT::Act;
using GRADIENT::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace RAMPS = TOOLS::GRADIENT;

constexpr STRING::Hot NAME = "gradient.pull";
constexpr Whole SHARE = 16;
constexpr Whole GRADED = 105;

GRADIENT::Told last;
Float freed = 0.0f;

auto opened(Act &now) -> Flag {
  if (now.opened) return true;
  const DRAFT::Answer answer = DRAFT::open(
    now.document, {.first = now.first, .second = now.second}, ::SHARE);
  if (answer == DRAFT::REFUSED) now = {};
  return answer == DRAFT::OPEN && (now.opened = true);
}

void graded(Act &now) {
  const Flag apart = now.ends.from != now.ends.to;
  if (apart && now.graded != now.ends) {
    DRAFT::grade(RAMPS::ramp(now.ends, now.choice, now.first, now.second));
    now.graded = now.ends;
  }
  if (apart == now.shown) return;
  now.shown = apart;
  DRAFT::cover(
    apart ? now.mask : PICTURE::Mask{.size = now.mask.size}, now.tiles);
}

void pulled() {
  Act &now = act();
  if (now.document == 0 || !::opened(now)) return;
  if (!DRAFT::GET::standing()) {
    const Flag held = !now.released;
    static_cast<void>(GRADIENT::drop());
    return held ? static_cast<void>(PRESS::drop()) : void();
  }
  if (!GRADIENT::sought()) return;
  ::graded(now);
  if (!now.released) return;
  now.shown ? DRAFT::land() : DRAFT::drop();
  now = {};
}

void turned() {
  if (const Act &now = act(); now.document != 0) {
    if (!std::exchange(::last.stands, true)) ::last.frames = 0;
    ::last.ends = now.ends;
    if (!now.released) ::freed = DISK::GET::clock();
  }
  if (!::last.stands) return;
  ::pulled();
  ++::last.frames;
  ::last.seconds = DISK::GET::clock() - ::freed;
  ::last.stands = act().document != 0 || DRAFT::GET::standing();
}

void told(const DOCUMENTS::Told &told) {
  if (told.edit.kind != PICTURE::FRAMED || told.document != act().document)
    return;
  const Integer sign = told.way == DOCUMENTS::UNDONE ? 1 : -1;
  for (PICTURE::Cell *end : {&act().ends.from, &act().ends.to}) {
    end->x += sign * told.edit.corner.x;
    end->y += sign * told.edit.corner.y;
  }
}

void closed(Whole document) {
  if (document == act().document) static_cast<void>(GRADIENT::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::GRADED, .turn = ::turned}) &&
  DOCUMENTS::offer({.name = ::NAME, .told = ::told, .closed = ::closed});

}  // namespace

auto PIXELS::VIEWS::GRADIENT::GET::told() -> const Told & { return ::last; }
