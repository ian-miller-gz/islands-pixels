// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "tools", NOTHING = "none";
constexpr Float ROW = 28.0f;

auto said(Flag yes) -> STRING::Hot { return yes ? "yes" : "no"; }

auto given() -> Float {
  const ROOM::Box body = ROOM::boxed(SPLIT::GET::body(SPLIT::GET::focus()));
  return ROOM::GET::window().w - ROOM::AIR - body.x - body.w;
}

void told(SHELL::Session &session) {
  const GUI::Handle page = FACE::GET::page(PANEL::PAGE);
  const GUI::Position at = GUI::GET::origin(page, PANEL::PLATE);
  const GUI::Extent size = GUI::GET::measured(page, PANEL::PLATE);
  const String reached = String(GUI::GET::editing(page));
  const Whole front = DOCUMENTS::GET::front();
  session.print(
    std::format(
      "tools hand {} page {:.0f} tall {:.0f} docked {} from {:.0f},{:.0f} "
      "gives {:.0f} reached {} undo {} redo {} edits {}",
      ROSTER::GET::hand().name, PANEL::GET::options() / ::ROW, size.h,
      ::said(PANEL::GET::place().docked), ROOM::GET::window().w - at.x - size.w,
      at.y, ::given(), reached.empty() ? ::NOTHING : reached,
      ::said(STEPS::GET::undoable()), ::said(STEPS::GET::redoable()),
      front == 0 ? 0 : DOCUMENTS::GET::document(front).history.count));
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints how the tool panel stands", ::told});

}  // namespace
