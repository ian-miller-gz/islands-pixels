// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.face.sheets.hpp"
#include "views.foot.hpp"
#include "views.hearing.hpp"
#include "views.hearing.struck.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot BASE = "pixels";

GUI::Handle given = GUI::NONE;
auto (*lent)() -> Flag = nullptr;
void (*first)() = nullptr;

auto listener() -> GUI::Handle {
  if (::given != GUI::NONE) return ::given;
  const GUI::Handle raised = FACE::GET::raised();
  if (raised != GUI::NONE) return raised;
  const GUI::Handle open = FACE::GET::open();
  return open == GUI::NONE ? FACE::GET::page(::BASE) : open;
}

auto pressed() -> GUI::Handle {
  for (const FACE::Sheet &sheet : FACE::sheets())
    if (sheet.shown && GUI::GET::pressed(sheet.handle)) return sheet.handle;
  return GUI::NONE;
}

void left(GUI::Handle open) {
  if (open == GUI::NONE || !GUI::GET::seated(open)) return;
  if (!GUI::GET::pressed(open)) GUI::edit(open, "");
}

}  // namespace

void PIXELS::VIEWS::HEARING::give(GUI::Handle document) {
  ::given = document;
  GUI::claim(document, true);
}

void PIXELS::VIEWS::HEARING::take() {
  if (::given != GUI::NONE) GUI::claim(::given, false);
  ::given = GUI::NONE;
}

void PIXELS::VIEWS::HEARING::lend(auto (*polled)()->Flag) { ::lent = polled; }

void PIXELS::VIEWS::HEARING::pressed(void (*told)()) { ::first = told; }

auto PIXELS::VIEWS::HEARING::GET::given() -> Flag {
  return ::given != GUI::NONE;
}

void PIXELS::VIEWS::HEARING::hear() {
  if (::lent != nullptr && ::lent()) return;
  GUI::focus(::listener(), true);
  const GUI::Handle open = FACE::GET::open();
  GUI::poll();
  if (::given != GUI::NONE) return;
  const Struck key = struck();
  const Flag press = ::pressed() != GUI::NONE;
  if (press && ::first != nullptr) ::first();
  if (press || key.stands) FOOT::lower(FOOT::TOLD);
  if (key.stands) met(key);
  if (press) ::left(open);
}
