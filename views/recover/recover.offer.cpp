// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "recover.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace FILING = SESSION::FILING;
namespace KEPT = SESSION::RECOVER;

Flag started = false;
String opened;

auto idle() -> Flag {
  return *RAISED::GET::standing() == '\0' && *MENU::GET::standing() == '\0' &&
         *QUESTION::GET::standing() == '\0' &&
         *CHOOSER::GET::standing() == '\0' && *PRESS::GET::taker() == '\0' &&
         !FACE::GET::standing();
}

void landed() {
  for (const FILING::Landed &one : FILING::GET::landed())
    if (one.kind == FILING::OPENED && one.answer == FILING::DONE) {
      const Flag waits = !KEPT::GET::offered(one.path).empty();
      if (waits) ::opened = one.path;
    }
}

void told(Flag whole) {
  FOOT::note(FOOT::TOLD, whole ? "note.recovered" : "note.unread");
}

}  // namespace

void PIXELS::VIEWS::RECOVER::offer() {
  ::landed();
  if (!KEPT::GET::ready() || !::idle()) return;
  if (!std::exchange(::started, true) && !KEPT::GET::offered({}).empty()) {
    ::opened.clear();
    return raise({.mode = OFFER}, {});
  }
  if (::opened.empty()) return;
  const String path = std::exchange(::opened, {});
  if (!KEPT::GET::offered(path).empty())
    raise({.mode = OFFER, .path = path}, DOOR);
}

void PIXELS::VIEWS::RECOVER::answered(GUI::Handle page) {
  const String path = standing().path;
  const Flag take = GUI::GET::clicked(page, TAKE);
  const Flag drop = GUI::GET::clicked(page, DROP);
  if (take) KEPT::take(path, ::told);
  if (drop) KEPT::drop(path);
  if (take || drop) RAISED::lower();
}
