// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/graphics/windows.hpp>

#include "views.face.sheets.hpp"
#include "views.room.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using FACE::Sheet;

void moved(Sheet &sheet, const GFX::Viewport &place) {
  if (sheet.place == place) return;
  sheet.place = place;
  const ROOM::Box box = ROOM::boxed(place);
  const STRING::Hot panel = sheet.page.panel;
  GUI::set(sheet.handle, panel, GUI::Position{box.x, box.y});
  GUI::set(sheet.handle, panel, GUI::Extent{box.w, box.h});
}

auto shown(const Sheet &sheet, const GFX::Viewport &place) -> Flag {
  return sheet.handle != GUI::NONE && place.w > 0.0f && place.h > 0.0f;
}

auto asked(const FACE::Page &page) -> GFX::Viewport {
  if (page.place != nullptr) return page.place();
  if (page.seat != nullptr) return page.seat(page.name);
  return GFX::WINDOWS::MAIN::viewport();
}

auto seated(const FACE::Page &page) -> Flag {
  return *page.panel != '\0' && (page.place != nullptr || page.seat != nullptr);
}

}  // namespace

void PIXELS::VIEWS::FACE::place() {
  const GFX::Viewport whole = GFX::WINDOWS::MAIN::viewport();
  for (Sheet &sheet : sheets()) {
    const GFX::Viewport place = ::asked(sheet.page);
    const Flag shown = ::shown(sheet, place);
    if (shown || sheet.shown)
      GUI::place(sheet.handle, shown ? whole : GFX::Viewport{});
    if (shown && ::seated(sheet.page)) ::moved(sheet, place);
    sheet.shown = shown;
  }
}

void PIXELS::VIEWS::FACE::draw(GFX::Pass &pass) {
  for (const Sheet &sheet : sheets()) {
    if (!sheet.shown || sheet.handle == GUI::NONE) continue;
    if (sheet.page.under != nullptr) sheet.page.under(pass);
    GUI::flush(sheet.handle, pass);
  }
}
