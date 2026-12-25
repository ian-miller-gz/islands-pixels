// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot CROP = "palette.naming", FIELD = "palette.rename";

Whole now = 0;

auto closed() -> String {
  const GUI::Handle page = VIEWS::PALETTE::GET::page();
  ::now = 0;
  if (GUI::GET::editing(page) == ::FIELD) GUI::edit(page, "");
  GUI::set(page, ::CROP, GUI::Visibility{false});
  return PICTURE::STACK::typed(String(GUI::GET::text(page, ::FIELD)));
}

void taken() {
  if (::now == 0) return;
  const Whole document = ::now;
  const String name = ::closed();
  if (name.empty() || !DOCUMENTS::GET::stands(document)) return;
  PIXELS::PALETTE::Palette palette = DOCUMENTS::GET::picture(document).palette;
  if (name == palette.name) return;
  SHELF::renamed(palette, name);
  palette.name = name;
  static_cast<void>(VIEWS::PALETTE::take(document, palette));
}

auto escaped(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (::now == 0 || struck.code != INPUT::KEYS::ESCAPE) return HEARING::PASSED;
  static_cast<void>(::closed());
  return HEARING::TAKEN;
}

const Flag filed =
  HEARING::offer(
    HEARING::Gate{.name = ::FIELD, .rank = HEARING::CELL, .hear = ::escaped}) &&
  FACE::offer(FACE::Stay{.name = ::FIELD, .left = ::taken});

}  // namespace

void PIXELS::VIEWS::PALETTE::rename(Whole document) {
  ::taken();
  if (!DOCUMENTS::GET::stands(document)) return;
  const GUI::Handle page = GET::page();
  const String name = DOCUMENTS::GET::picture(document).palette.name;
  ::now = document;
  GUI::set(page, ::CROP, GUI::Visibility{true});
  GUI::set(page, ::FIELD, GUI::Text{name});
  GUI::edit(page, ::FIELD);
  GUI::set(page, ::FIELD, GUI::Caret{name.size(), 0});
}

void PIXELS::VIEWS::PALETTE::naming() {
  if (::now == 0) return;
  const GUI::Handle page = GET::page();
  const Flag open = GUI::GET::seated(page) &&
                    GUI::GET::editing(page) == ::FIELD &&
                    !GUI::GET::committed(page, ::FIELD);
  if (!open || ::now != DOCUMENTS::GET::front()) ::taken();
}
