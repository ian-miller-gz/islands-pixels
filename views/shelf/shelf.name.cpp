// SPDX-License-Identifier: AGPL-3.0-or-later
#include "shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot WINDOW = "keep", FIELD = "keep.name";
constexpr STRING::Hot SAVE = "keep.save";

Whole document = 0;

void opened() {
  const GUI::Handle page = RAISED::GET::page();
  const String name = SESSION::LIBRARY::free(SHELF::shown().name);
  ::document = DOCUMENTS::GET::front();
  GUI::set(page, ::FIELD, GUI::Text{name});
  GUI::edit(page, ::FIELD);
  GUI::set(page, ::FIELD, GUI::Caret{name.size(), 0});
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  if (::document != DOCUMENTS::GET::front()) return RAISED::lower();
  if (!GUI::GET::clicked(page, ::SAVE) && !GUI::GET::committed(page, ::FIELD))
    return;
  PIXELS::PALETTE::Palette palette = SHELF::shown();
  const String name =
    PIXELS::PALETTE::NAMES::typed(String(GUI::GET::text(page, ::FIELD)));
  if (name.empty()) return;
  palette.name = name;
  RAISED::lower();
  SHELF::keep(::document, palette);
}

const Flag filed = RAISED::offer(
  {.name = ::WINDOW,
   .panel = "keep.window",
   .title = "keep.title",
   .first = ::FIELD,
   .call = ::SAVE,
   .opened = ::opened,
   .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::SHELF::keepas() {
  if (GET::able()) RAISED::raise(::WINDOW, {PAGE, OTHER});
}
