// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "../../views.hpp"
#include "brush.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using BRUSH::Stroke;
using BRUSH::stroke;
using VIEWPORT::Point;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "brush.stroke";
constexpr Whole WALKED = 105;

Map<Whole, Point> ends;

auto opened(Stroke &now) -> Flag {
  if (now.opened) return true;
  const DRAFT::Answer answer =
    DRAFT::open(now.document, now.ink, BRUSH::GET::share());
  if (answer == DRAFT::REFUSED) now = {};
  if (answer != DRAFT::OPEN) return false;
  now.path.mask.size = DOCUMENTS::GET::picture(now.document).size;
  now.straight = now.straight && ::ends.contains(now.document);
  return now.opened = true;
}

void walked(Stroke &now) {
  for (const Point point : std::exchange(now.points, {})) {
    const Vector<Whole> touched =
      now.straight
        ? TOOLS::BRUSH::straight(now.path, ::ends.at(now.document), point)
        : TOOLS::BRUSH::along(now.path, point);
    DRAFT::cover(now.path.mask, touched);
    now.at = point;
  }
}

void turned() {
  Stroke &now = stroke();
  if (now.document == 0 || !::opened(now)) return;
  if (!DRAFT::GET::standing()) {
    static_cast<void>(BRUSH::drop());
    return static_cast<void>(PRESS::drop());
  }
  ::walked(now);
  if (!now.released) return;
  DRAFT::land();
  ::ends.insert_or_assign(now.document, now.at);
  now = {};
}

void told(const DOCUMENTS::Told &told) {
  if (told.edit.kind != PICTURE::FRAMED) return;
  ::ends.erase(told.document);
  if (told.document != stroke().document) return;
  const Float sign = told.way == DOCUMENTS::UNDONE ? 1.0f : -1.0f;
  for (Point &point : stroke().points) {
    point.x += sign * Float(told.edit.corner.x);
    point.y += sign * Float(told.edit.corner.y);
  }
}

void closed(Whole document) {
  ::ends.erase(document);
  if (document == stroke().document) static_cast<void>(BRUSH::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::WALKED, .turn = ::turned}) &&
  DOCUMENTS::offer({.name = ::NAME, .told = ::told, .closed = ::closed});

}  // namespace
