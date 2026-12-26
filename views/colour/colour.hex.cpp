// SPDX-License-Identifier: AGPL-3.0-or-later
#include "colour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PIXELS::PALETTE::Colour;
namespace HEX = PIXELS::PALETTE::HEX;

constexpr STRING::Hot FIELD = "colour.hex", OLD = "colour.old";

void taken(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::OLD)) {
    const String name = COLOUR::GET::now().name;
    COLOUR::back(COLOUR::GET::first());
    COLOUR::call(name);
  }
  if (!COLOUR::typed(page, ::FIELD)) return;
  Colour colour = COLOUR::GET::trial();
  const String text = STRING::trim(String(GUI::GET::text(page, ::FIELD)));
  if (HEX::colour(text, colour) && colour != COLOUR::GET::trial())
    COLOUR::give(colour);
}

auto edited(GUI::Handle page) -> Flag {
  return GUI::GET::seated(page) && GUI::GET::editing(page) == ::FIELD;
}

void shown(GUI::Handle page) {
  const Colour colour = COLOUR::GET::trial();
  const Flag clear = colour.alpha != PIXELS::PALETTE::WHOLE;
  if (!::edited(page))
    GUI::set(page, ::FIELD, GUI::Text{"#" + HEX::written(colour, clear)});
  GUI::set(
    page, "colour.old.ink", CELLS::coloured(COLOUR::GET::first().colour));
  GUI::set(page, "colour.new.ink", CELLS::coloured(colour));
}

}  // namespace

auto PIXELS::VIEWS::COLOUR::hex() -> Part { return {::taken, ::shown}; }
