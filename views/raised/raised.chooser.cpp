// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.chooser.hpp"

#include <island/gui/dialog.hpp>

#include "raised.internal.hpp"
#include "raised.menu.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace NATIVE = GUI::DIALOG;

constexpr STRING::Hot PAGE = "chooser", SOURCE = "islands.dialog",
                      FRAME = "frame";
constexpr Float WIDE = 460.0f, DEEP = 380.0f;
constexpr NATIVE::Mode MODES[] = {NATIVE::OPEN, NATIVE::SAVE};
constexpr Char BETWEEN = '/';

STRING::Hot name = "";
RAISED::Hung hung;
Map<String, String> answers;

void answered(const String &path) {
  ::answers[::name] = path;
  ::name = "";
}

void laid() {
  RAISED::hang(::hung, ::WIDE, ::DEEP);
  const GUI::Handle page = GUI::GET::document(::SOURCE);
  GUI::set(page, ::FRAME, GUI::NORTHWEST);
  GUI::set(page, ::FRAME, GUI::Position{::hung.box.x, ::hung.box.y});
  static_cast<void>(NATIVE::place(ROOM::placed(ROOM::GET::window())));
}

auto polled() -> Flag {
  if (*::name == '\0') return false;
  if (NATIVE::GET::active()) ::laid();
  const NATIVE::Result result = NATIVE::poll();
  if (result == NATIVE::ACCEPTED) ::answered(NATIVE::GET::path());
  if (result == NATIVE::CANCELLED || result == NATIVE::INACTIVE) ::answered("");
  return result != NATIVE::INACTIVE;
}

auto seeded(const CHOOSER::Ask &ask) -> String {
  String path = ask.folder;
  if (!path.empty() && path.back() != ::BETWEEN) path += ::BETWEEN;
  return path + ask.name;
}

auto placed() -> GFX::Viewport {
  return ROOM::placed(*::name == '\0' ? ROOM::Box{} : ROOM::GET::window());
}

const Flag filed = FACE::offer(
  FACE::Page{
    .name = ::PAGE,
    .layout = ::PAGE,
    .rank = FACE::CHOOSER,
    .place = ::placed,
    .under = NATIVE::flush});

}  // namespace

void PIXELS::VIEWS::CHOOSER::raise(
  STRING::Hot whose, const Ask &ask, const RAISED::Control &at) {
  if (*::name != '\0') ::answered("");
  MENU::lower();
  RAISED::close();
  ::answers.erase(whose);
  HEARING::lend(::polled);
  ::name = whose;
  RAISED::hang(::hung, at, RAISED::BESIDE);
  NATIVE::open(::MODES[ask.mode], ::seeded(ask).c_str(), ask.ending.c_str());
  if (NATIVE::GET::active()) ::laid();
}

auto PIXELS::VIEWS::CHOOSER::taken(STRING::Hot whose, String &path) -> Flag {
  const auto answer = ::answers.extract(whose);
  if (answer.empty()) return false;
  path = answer.mapped();
  return true;
}

auto PIXELS::VIEWS::CHOOSER::GET::standing() -> STRING::Hot { return ::name; }
