// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include <island/gui/dialog.hpp>

#include "../views.frame.hpp"
#include "raised.internal.hpp"
#include "raised.menu.internal.hpp"
#include "raised.question.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

String page, panel;
GUI::Handle ours = GUI::NONE;
Flag down = false;

auto windowed(GUI::Position at) -> STRING::Hot {
  const ROOM::Box &box = RAISED::state().hung.box;
  if (RAISED::window() == nullptr || !RAISED::holds(box, at)) return "";
  return at.y < box.y + RAISED::HEAD ? RAISED::PLATE : RAISED::state().name;
}

auto questioned(GUI::Position at) -> Flag {
  if (*QUESTION::GET::standing() == '\0') return false;
  if (RAISED::holds(QUESTION::box(), at)) return true;
  return RAISED::window() != nullptr && at.y >= ROOM::GET::top();
}

auto claimant(GUI::Position at) -> STRING::Hot {
  if (HEARING::GET::given() || GUI::DIALOG::GET::active()) return "";
  if (::questioned(at)) return QUESTION::PAGE;
  if (RAISED::holds(MENU::box(), at)) return MENU::PAGE;
  const STRING::Hot window = ::windowed(at);
  if (*window != '\0') return window;
  const RAISED::Control rests = {::page.c_str(), ::panel.c_str()};
  return RAISED::holds(RAISED::box(rests), at) ? rests.page : "";
}

void claimed(GUI::Handle wanted) {
  const GUI::Handle stands = GUI::GET::claimed();
  if (stands != GUI::NONE && stands != ::ours) {
    ::ours = GUI::NONE;
    return;
  }
  if (stands != GUI::NONE && ::ours != wanted) GUI::claim(::ours, false);
  ::ours = wanted;
  if (wanted != GUI::NONE) GUI::claim(wanted, true);
}

void turned() {
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  const Flag pulls = ::down && !pointer.rose.on;
  ::down = pointer.left || pointer.middle || pointer.right;
  if (pulls) return;
  const Flag rose = pointer.rose.on;
  const ROOM::Box at = ROOM::boxed(
    {rose ? pointer.rose.x : pointer.x, rose ? pointer.rose.y : pointer.y, 0.0f,
     0.0f});
  ::claimed(FACE::GET::page(::claimant({at.x, at.y})));
}

const Flag filed =
  VIEWS::offer(Turn{.name = "raised.pointer", .stage = HEAD, .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::RAISED::rest(STRING::Hot page, STRING::Hot panel) {
  ::page = page;
  ::panel = panel;
}
