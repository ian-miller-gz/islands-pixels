// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include <logger.hpp>

#include "../disk.hpp"
#include "../text.hpp"
#include "views.face.sheets.hpp"
#include "views.text.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using FACE::Sheet;

constexpr STRING::Hot ENDING = ".gui", CATEGORY = "~/pixels/face";

String root;

auto path(const Sheet &sheet) -> String {
  return ::root + sheet.page.layout + ::ENDING;
}

auto shared(const Sheet &sheet) -> Flag {
  return std::ranges::count_if(FACE::sheets(), [&](const Sheet &one) {
           return std::string_view(one.page.layout) == sheet.page.layout;
         }) > 1;
}

void stood(Sheet &sheet) {
  sheet.handle = sheet.filed ? GUI::load(sheet.source.c_str())
                             : GUI::load(sheet.source.c_str(), sheet.bytes);
}

}  // namespace

void PIXELS::VIEWS::FACE::load(Sheet &sheet) {
  if (sheet.handle != GUI::NONE) GUI::remove(sheet.handle);
  const Flag shared = ::shared(sheet);
  sheet.filed = !sheet.given && !shared;
  sheet.source = shared ? ::root + sheet.page.name : ::path(sheet);
  if (shared && !sheet.given)
    static_cast<void>(DISK::read(::path(sheet), sheet.bytes, MOST));
  ::stood(sheet);
  if (sheet.handle == GUI::NONE && sheet.given) {
    sheet.given = false;
    return load(sheet);
  }
  sheet.shown = false;
  sheet.place = {};
  if (sheet.handle != GUI::NONE) VIEWS::TEXT::lay(sheet.handle);
}

void PIXELS::VIEWS::FACE::renew() {
  for (Sheet &sheet : sheets()) {
    if (sheet.handle != GUI::NONE) GUI::remove(sheet.handle);
    sheet.handle = GUI::NONE;
  }
  static_cast<void>(PIXELS::TEXT::open(::root.c_str()));
}

void PIXELS::VIEWS::FACE::stand() {
  for (Sheet &sheet : sheets()) {
    const GUI::Handle stands = GUI::GET::document(sheet.source.c_str());
    sheet.place = {};
    if (stands == GUI::NONE || stands != sheet.handle) {
      sheet.handle = GUI::NONE;
      load(sheet);
    } else {
      VIEWS::TEXT::lay(stands);
    }
  }
}

auto PIXELS::VIEWS::FACE::open(STRING::Hot assets) -> Status {
  ::root = assets;
  wear();
  for (Sheet &sheet : sheets()) {
    load(sheet);
    if (sheet.handle != GUI::NONE) continue;
    LOGGER::get(::CATEGORY).error("layout refused " + ::path(sheet));
    return 1;
  }
  return 0;
}

void PIXELS::VIEWS::FACE::close() {
  for (Sheet &sheet : sheets()) {
    if (sheet.handle != GUI::NONE) GUI::remove(sheet.handle);
    sheet.handle = GUI::NONE;
    sheet.given = false;
  }
}
