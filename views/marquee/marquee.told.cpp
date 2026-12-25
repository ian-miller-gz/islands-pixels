// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../disk.hpp"
#include "../../session.hpp"
#include "../../text.hpp"
#include "marquee.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using MARQUEE::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SIZE = "canvas.size", NAME = "marquee.told";
constexpr Whole STOOD = 104;
constexpr Whole SAID = 955;

Float freed = 0.0f;

void stood() {
  if (act().document == 0) return;
  SELECTION::Told told = SELECTION::GET::told();
  if (!told.stands || !act().released) ::freed = DISK::GET::clock();
  told.stands = true;
  SELECTION::tell(told);
}

void said() {
  const MARQUEE::Act &now = act();
  SELECTION::Told told = SELECTION::GET::told();
  if (!told.stands) return;
  told.stands = now.document != 0;
  told.seconds = DISK::GET::clock() - ::freed;
  SELECTION::tell(told);
  if (now.document == 0 || now.released || !MARQUEE::meant(now)) return;
  const auto [x, y, w, h] = MARQUEE::extent(now);
  FOOT::say(
    FOOT::SIZE,
    PIXELS::TEXT::fill(::SIZE, {std::to_string(w), std::to_string(h)}));
}

void told(const DOCUMENTS::Told &told) {
  MARQUEE::Act &now = act();
  if (told.edit.kind != PICTURE::FRAMED || told.document != now.document)
    return;
  const Integer sign = told.way == DOCUMENTS::UNDONE ? 1 : -1;
  const auto moved = [&](PICTURE::Cell &cell) {
    cell.x += sign * told.edit.corner.x;
    cell.y += sign * told.edit.corner.y;
  };
  moved(now.from);
  moved(now.to);
  for (PICTURE::Cell &cell : now.path.cells) moved(cell);
  now.stale = true;
}

void closed(Whole document) {
  if (document == act().document) static_cast<void>(MARQUEE::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::STOOD, .turn = ::stood}) &&
  VIEWS::offer(
    Turn{
      .name = "marquee.said", .stage = TURN, .rank = ::SAID, .turn = ::said}) &&
  DOCUMENTS::offer({.name = ::NAME, .told = ::told, .closed = ::closed});

}  // namespace
