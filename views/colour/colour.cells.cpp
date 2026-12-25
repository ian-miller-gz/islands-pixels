// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "colour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using COLOUR::Mark;
using PIXELS::PALETTE::Channel;
using PIXELS::PALETTE::Colour;
namespace HSV = PIXELS::PALETTE::HSV;
using HSV::Mix;

constexpr STRING::Hot ALPHA = "colour.a", LETTER = "colour.a.name";
constexpr Integer DEGREES = Integer(HSV::ROUND) - 1;
constexpr Integer PARTS = Integer(HSV::HUNDRED);
constexpr Integer FULL = PIXELS::PALETTE::WHOLE;

struct Cell {
  STRING::Hot id = "";
  Integer most = 0;
  auto (*told)(const Mark &now) -> Whole = nullptr;
  void (*take)(Mark now, Integer number) = nullptr;
};

template <Float Mix::*PART>
constexpr Cell PORTION = {
  "", ::PARTS, [](const Mark &now) { return HSV::percent(now.mix.*PART); },
  [](Mark now, Integer number) {
    now.mix.*PART = Float(number) / HSV::HUNDRED;
    COLOUR::give(now.mix);
  }};

template <Channel Colour::*PART>
constexpr Cell BYTE = {
  "", ::FULL, [](const Mark &now) { return Whole(now.colour.*PART); },
  [](Mark now, Integer number) {
    now.colour.*PART = Channel(number);
    COLOUR::give(now.colour);
  }};

constexpr auto named(STRING::Hot id, Cell cell) -> Cell {
  cell.id = id;
  return cell;
}

constexpr Cell NUMBERS[] = {
  {"colour.h", ::DEGREES, [](const Mark &now) { return HSV::degrees(now.mix); },
   [](Mark now, Integer number) {
     now.mix.hue = Float(number);
     COLOUR::give(now.mix);
   }},
  ::named("colour.s", ::PORTION<&Mix::saturation>),
  ::named("colour.v", ::PORTION<&Mix::value>),
  ::named("colour.r", ::BYTE<&Colour::red>),
  ::named("colour.g", ::BYTE<&Colour::green>),
  ::named("colour.b", ::BYTE<&Colour::blue>),
  ::named(::ALPHA, ::BYTE<&Colour::alpha>)};

auto given(GUI::Handle page, const Cell &cell, Integer stood) -> Integer {
  Integer number = stood;
  if (NUMBER::turned(page, cell.id) && !COLOUR::deaf())
    number = Integer(std::lround(GUI::GET::value(page, cell.id)));
  if (COLOUR::typed(page, cell.id))
    number = STRING::number<Integer>(
      STRING::trim(String(GUI::GET::text(page, cell.id))), stood);
  return std::clamp(number, Integer{0}, cell.most);
}

void taken(GUI::Handle page) {
  for (const Cell &cell : ::NUMBERS) {
    const Mark now = COLOUR::GET::now();
    const Integer stood = Integer(cell.told(now));
    const Integer number = ::given(page, cell, stood);
    if (number != stood) cell.take(now, number);
  }
}

void shown(GUI::Handle page) {
  const Mark now = COLOUR::GET::now();
  for (const auto &[id, most, told, take] : ::NUMBERS)
    NUMBER::write(page, {id, Integer(told(now)), 0, most});
  const Flag clears = COLOUR::GET::subject().kind != COLOUR::SWATCH;
  GUI::set(page, ::ALPHA, GUI::Visibility{clears});
  GUI::set(page, ::LETTER, GUI::Visibility{clears});
}

}  // namespace

auto PIXELS::VIEWS::COLOUR::cells() -> Part { return {::taken, ::shown}; }
