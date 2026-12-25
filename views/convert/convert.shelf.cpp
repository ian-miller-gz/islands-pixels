// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;

constexpr STRING::Hot LIST = "convert.shelf", PLATE = "convert.list";
constexpr STRING::Hot BUTTON = "convert.palette";
constexpr Float COUNT = 40.0f;
constexpr Whole MOST = 8;
constexpr Float PITCH = 22.0f, SIZE = 14.0f, SMALL = 13.0f, AIR = 4.0f;

void written(GUI::Handle page) {
  const Whole first = GUI::GET::first(page, ::LIST);
  const Whole window = GUI::GET::window(page, ::LIST);
  for (Whole at = 0; at < window && first + at < counted(); ++at) {
    const Whole row = first + at;
    const String id = std::format("{}.{}", ::LIST, at);
    const String name = id + ".name", tick = id + ".tick";
    const Flag able = !rowed(row).swatches.empty();
    const Float room = GUI::GET::extent(page, name.c_str()).w;
    GUI::set(page, id.c_str(), GUI::Style{able ? "entry" : IDLE});
    GUI::set(
      page, name.c_str(),
      GUI::Text{std::format(
        "{} ({})", ROOM::cut(called(row), ::SMALL, room - ::COUNT),
        rowed(row).swatches.size())});
    GUI::set(
      page, name.c_str(),
      able ? GUI::GET::style(page, "ink").color
           : GUI::GET::style(page, IDLE).edge);
    GUI::set(page, tick.c_str(), GUI::Visibility{row == standing()});
  }
}

void raised(GUI::Handle page) {
  const Float deep = Float(std::min(counted(), ::MOST)) * ::PITCH;
  const Float foot = GUI::GET::position(page, ::BUTTON).y - ::AIR;
  const Float x = GUI::GET::position(page, ::BUTTON).x;
  const Float wide = GUI::GET::extent(page, ::BUTTON).w;
  GUI::set(page, ::PLATE, GUI::Position{x, foot - deep});
  for (const STRING::Hot id : {::PLATE, ::LIST})
    GUI::set(page, id, GUI::Extent{wide, deep});
  GUI::set(page, ::LIST, GUI::Rows{counted()});
}

void taken(GUI::Handle page) {
  const Whole row = GUI::GET::cursor(page, ::LIST);
  if (row >= counted() || rowed(row).swatches.empty()) return;
  numbers().palette = row == 0 ? String() : rowed(row).name;
}

auto within(GUI::Handle page) -> Flag {
  return !GUI::GET::pressed(page) || GUI::GET::hover(page).starts_with(::LIST);
}

auto stands(GUI::Handle page) -> Flag {
  const Flag stood = GUI::GET::visibility(page, ::PLATE);
  if (GUI::GET::clicked(page, ::BUTTON))
    return !stood && numbers().wear == PURE::STAGES::CHOSEN;
  if (!stood || !GUI::GET::activated(page, ::LIST))
    return stood && ::within(page);
  ::taken(page);
  return false;
}

}  // namespace

void PIXELS::VIEWS::CONVERT::shelf(GUI::Handle page) {
  const Flag stood = ::stands(page);
  GUI::set(page, ::PLATE, GUI::Visibility{stood});
  if (stood) ::raised(page), ::written(page);
  const Float room = GUI::GET::extent(page, ::BUTTON).w - 2 * ::AIR;
  GUI::set(
    page, ::BUTTON, GUI::Text{ROOM::cut(called(standing()), ::SIZE, room)});
}

auto PIXELS::VIEWS::CONVERT::shut(GUI::Handle page) -> Flag {
  if (!GUI::GET::visibility(page, ::PLATE)) return false;
  GUI::set(page, ::PLATE, GUI::Visibility{false});
  return true;
}
