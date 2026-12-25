// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../session.hpp"
#include "tools.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PIXELS::TOOLS::PANEL::Room;
using PIXELS::TOOLS::PANEL::Spot;

constexpr STRING::Hot ROOM_OF = "tools.room";
constexpr Whole FARTHEST = 16384;

PANEL::Place place;
GUI::Position written;

struct Kept {
  static auto get() -> PANEL::Place { return PANEL::GET::place(); }
  static void set(const PANEL::Place &place) { PANEL::stand(place); }
  static void parts(PANEL::Place &place, auto &visit) {
    visit("docked", place.docked, 0, 1);
    visit("x", place.spot.x, 0, ::FARTHEST);
    visit("y", place.spot.y, 0, ::FARTHEST);
  }
};

auto room() -> Room {
  const ROOM::Box window = ROOM::GET::window();
  return {window.w, window.h, ROOM::GET::top()};
}

void pulled(GUI::Handle page, Float top) {
  const Flag moved = GUI::GET::moved(page, PANEL::HANDLE);
  if (!moved && !GUI::GET::held(page)) return;
  const GUI::Position at = GUI::GET::position(page, PANEL::HANDLE);
  if (::place.docked || at == ::written) return;
  ::place.spot = {std::round(-at.x), std::round(at.y + top)};
}

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tools"));

}  // namespace

void PIXELS::VIEWS::PANEL::stand(const Place &place) { ::place = place; }

auto PIXELS::VIEWS::PANEL::GET::place() -> const Place & { return ::place; }

void PIXELS::VIEWS::PANEL::settle(GUI::Handle page) {
  namespace PLACES = PIXELS::TOOLS::PANEL;
  const Room room = ::room();
  ::pulled(page, room.top);
  const Float tall = PLACES::tall(GET::options());
  const Spot spot = ::place.docked ? PLACES::docked(room)
                                   : PLACES::inside(::place.spot, room, tall);
  ::written = {-spot.x, spot.y - room.top};
  GUI::set(page, ::ROOM_OF, GUI::Position{0.0f, room.top});
  GUI::set(page, HANDLE, ::written);
  GUI::set(page, PLATE, GUI::Extent{PLACES::WIDE, tall});
}
