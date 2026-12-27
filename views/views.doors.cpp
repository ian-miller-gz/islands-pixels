// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "views.face.hpp"
#include "views.frame.hpp"
#include "raised/raised.hpp"
#include "raised/raised.menu.hpp"
#include "views.settings.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using RAISED::Control;

constexpr STRING::Hot BASE = "pixels";

struct Door {
  STRING::Hot button = "", raises = "";
  void (*act)(STRING::Hot name, const Control &at) = nullptr;
};
constexpr Door DOORS[] = {
  {"door.file", "file", MENU::raise},
  {"door.picture", "picture", MENU::raise},
  {"door.export", "export", RAISED::raise},
  {SETTINGS::DOOR.id, SETTINGS::NAME, RAISED::raise}};

auto same(const Control &one, const Control &other) -> Flag {
  return std::string_view(one.page) == other.page &&
         std::string_view(one.id) == other.id;
}

void opened(const Door &door) {
  const Control at = {::BASE, door.button};
  if (::same(RAISED::GET::at(), at))
    return RAISED::raise(RAISED::GET::standing(), at);
  if (::same(MENU::GET::raiser(), at)) return MENU::lower();
  door.act(door.raises, at);
}

void turned() {
  const GUI::Handle page = FACE::GET::page(::BASE);
  for (const Door &door : ::DOORS)
    if (GUI::GET::clicked(page, door.button) && FACE::GET::over() == page)
      return ::opened(door);
}

const Flag filed =
  VIEWS::offer(Turn{.name = "doors", .stage = TURN, .turn = ::turned});

}  // namespace
