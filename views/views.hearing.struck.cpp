// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include "views.face.sheets.hpp"
#include "views.hearing.struck.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Struck;
namespace NATIVE = INPUT::KEYS;

constexpr Whole FUNCTIONS = 12, TABLED = NATIVE::FUNCTION + FUNCTIONS;

auto keyed() -> NATIVE::Event {
  NATIVE::Event found;
  for (const FACE::Sheet &sheet : FACE::sheets()) {
    if (sheet.handle == GUI::NONE) continue;
    const NATIVE::Event event = GUI::GET::keyed(sheet.handle);
    if (event.action != NATIVE::TEXT || event.codepoint != 0) found = event;
  }
  return found;
}

auto bare() -> NATIVE::Event {
  for (Whole number = 1; number <= ::FUNCTIONS; ++number)
    if (INPUT::GET::pressed(NATIVE::FUNCTION + number))
      return {.action = NATIVE::HOTKEY, .codepoint = number};
  return {};
}

auto board() -> KEYS::Board {
  const auto keys = std::views::iota(Whole{1}, ::TABLED + 1);
  return {
    std::ranges::any_of(keys, INPUT::GET::pressed),
    std::ranges::any_of(keys, INPUT::GET::held)};
}

}  // namespace

auto PIXELS::VIEWS::HEARING::struck() -> Struck {
  NATIVE::Event event = ::keyed();
  if (event.action == NATIVE::TEXT && event.codepoint == 0) event = ::bare();
  const Flag none = event.action == NATIVE::TEXT && event.codepoint == 0;
  if (none || event.alt) return {};
  const KEYS::Chord chord = {
    event.action, event.codepoint, event.control, event.shift};
  return {KEYS::folded(chord), true, KEYS::repeated(chord, ::board())};
}
