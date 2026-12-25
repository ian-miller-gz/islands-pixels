// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include <island/gui/dialog.hpp>

#include "../cartridge.hpp"
#include "views.face.sheets.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using FACE::Sheet;

auto grounded(const Sheet &sheet) -> Flag {
  const STRING::Hot panel = sheet.page.panel;
  if (sheet.page.rank <= FACE::REGION || *panel == '\0') return false;
  if (!GUI::GET::visibility(sheet.handle, panel)) return false;
  const GUI::Position at = GUI::GET::spot(sheet.handle);
  const GUI::Position from = GUI::GET::origin(sheet.handle, panel);
  const GUI::Extent size = GUI::GET::measured(sheet.handle, panel);
  return at.x >= from.x && at.x < from.x + size.w && at.y >= from.y &&
         at.y < from.y + size.h;
}

auto under(const Sheet &sheet) -> Flag {
  return sheet.shown &&
         (!GUI::GET::hover(sheet.handle).empty() || ::grounded(sheet));
}

}  // namespace

auto PIXELS::VIEWS::FACE::GET::over() -> GUI::Handle {
  for (const Sheet &sheet : sheets() | std::views::reverse)
    if (::under(sheet)) return sheet.handle;
  return GUI::NONE;
}

auto PIXELS::VIEWS::FACE::GET::open() -> GUI::Handle {
  for (const Sheet &sheet : sheets() | std::views::reverse)
    if (sheet.handle != GUI::NONE && GUI::GET::seated(sheet.handle))
      return sheet.handle;
  return GUI::NONE;
}

auto PIXELS::VIEWS::FACE::GET::raised() -> GUI::Handle {
  for (const Sheet &sheet : sheets() | std::views::reverse)
    if (sheet.shown && sheet.page.rank >= RAISED && sheet.page.rank < EDITING)
      return sheet.handle;
  return GUI::NONE;
}

auto PIXELS::VIEWS::FACE::GET::standing() -> Flag {
  if (GUI::DIALOG::GET::active()) return true;
  return std::ranges::any_of(sheets(), [](const Sheet &sheet) {
    return GUI::GET::held(sheet.handle) || GUI::GET::seated(sheet.handle);
  });
}
