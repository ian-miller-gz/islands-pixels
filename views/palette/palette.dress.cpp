// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "palette.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace COLOURS = SESSION::COLOURS::GET;

constexpr STRING::Hot BETWEEN = " · ";
constexpr STRING::Hot ADD = "palette.add", EDIT = "palette.edit";
constexpr STRING::Hot DELETE = "palette.delete", TOLD = "palette.told";
constexpr STRING::Hot NEW = "palette.new", SAVE = "palette.save";
constexpr STRING::Hot OTHER = "palette.saveas";
constexpr Float SIZE = 14.0f, WIDE = 176.0f;

auto told(Whole front) -> String {
  if (front == 0) return {};
  const PIXELS::PALETTE::Palette &palette = VIEWS::PALETTE::shown();
  const Whole count = palette.swatches.size();
  const auto *machine = PIXELS::PALETTE::MACHINE::GET::machine(palette.machine);
  String text =
    count == 1 ? PIXELS::TEXT::get("palette.one")
               : PIXELS::TEXT::fill("palette.count", {std::to_string(count)});
  if (machine != nullptr) text += ::BETWEEN + machine->name;
  if (count > 0 && SHELF::GET::marked() == NONE)
    text += ::BETWEEN + PIXELS::TEXT::get("palette.unsaved");
  return text;
}

void hand(GUI::Handle page, const String &id, PIXELS::PALETTE::Colour colour) {
  const Flag taken = VIEWS::PALETTE::GET::taken();
  const String ink = id + ".ink", hint = id + ".hint";
  GUI::set(page, ink.c_str(), CELLS::coloured(colour));
  CELLS::dim(page, id.c_str(), !taken);
  GUI::set(
    page, hint.c_str(), GUI::Text{taken ? PIXELS::TEXT::get(hint) : String()});
}

}  // namespace

void PIXELS::VIEWS::PALETTE::dress() {
  const GUI::Handle page = GET::page();
  const Whole front = DOCUMENTS::GET::front();
  const Flag framed = GET::aimed(front) != NONE;
  GUI::set(page, NAME, GUI::Text{ROOM::cut(shown().name, ::SIZE, ::WIDE)});
  CELLS::dim(page, NAME, front == 0);
  CELLS::dim(page, ::ADD, front == 0);
  CELLS::dim(page, ::EDIT, !framed || !GET::taken());
  CELLS::dim(page, ::DELETE, !framed);
  CELLS::dim(page, DOOR, front == 0);
  CELLS::dim(page, ::NEW, front == 0);
  CELLS::dim(page, ::SAVE, !SHELF::GET::able() || SHELF::GET::marked() != NONE);
  CELLS::dim(page, ::OTHER, !SHELF::GET::able());
  GUI::set(page, ::TOLD, GUI::Text{::told(front)});
  ::hand(page, "palette.first", ::COLOURS::first());
  ::hand(page, "palette.second", ::COLOURS::second());
}

void PIXELS::VIEWS::PALETTE::buttons() {
  const GUI::Handle page = GET::page();
  const Whole front = DOCUMENTS::GET::front();
  const Whole aimed = GET::aimed(front);
  const auto clicked = [page](STRING::Hot id) {
    return GUI::GET::clicked(page, id);
  };
  if (clicked("palette.swap")) SESSION::COLOURS::swap();
  if (clicked("palette.first")) press({front, NONE, FIRST});
  if (clicked("palette.second")) press({front, NONE, SECOND});
  if (front == 0) return;
  if (clicked(NAME)) SHELF::raise();
  if (clicked(DOOR)) MENU::raise(PAGE, {PAGE, DOOR});
  if (clicked(::NEW)) begin(front);
  if (clicked(::SAVE) && SHELF::GET::marked() == NONE) SHELF::keep();
  if (clicked(::OTHER)) SHELF::keepas();
  if (clicked(::ADD)) add(front);
  if (clicked(::DELETE)) remove(front);
  if (clicked(::EDIT) && aimed != NONE) press({front, aimed, SWATCH, true});
}
