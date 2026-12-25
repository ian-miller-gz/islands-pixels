// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include "keys.hpp"

namespace {
using namespace PIXELS;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot CONTROL = "Ctrl+", SHIFT = "Shift+", ALT = "Alt+";
constexpr STRING::Hot FUNCTION = "F", APART = ", ", NEAR = " ";

struct Named {
  NATIVE::Action action = NATIVE::TEXT;
  STRING::Hot name = "";
};
constexpr Named ACTIONS[] = {
  {NATIVE::ENTER, "Enter"},    {NATIVE::LEFT, "←"},
  {NATIVE::RIGHT, "→"},        {NATIVE::UP, "↑"},
  {NATIVE::DOWN, "↓"},         {NATIVE::HOME, "Home"},
  {NATIVE::END, "End"},        {NATIVE::PRIOR, "PgUp"},
  {NATIVE::NEXT, "PgDn"},      {NATIVE::DELETE, "Delete"},
  {NATIVE::ERASE, "Backspace"}};

struct Sign {
  Whole code = 0;
  STRING::Hot name = "";
};
constexpr Sign SIGNS[] = {{NATIVE::TAB, "Tab"}, {NATIVE::ESCAPE, "Escape"},
                          {' ', "Space"},       {',', "Comma"},
                          {'.', "Full stop"},   {'\'', "Apostrophe"},
                          {'"', "Quote"}};

auto named(const KEYS::Chord &chord) -> String {
  if (chord.action == NATIVE::HOTKEY)
    return std::format("{}{}", ::FUNCTION, chord.code);
  for (const Named &row : ::ACTIONS)
    if (row.action == chord.action) return row.name;
  for (const Sign &row : ::SIGNS)
    if (row.code == chord.code) return row.name;
  return chord.code == 0 ? String() : String(1, Char(chord.code));
}

auto chorded(const KEYS::Chord &chord) -> String {
  String reading;
  if (chord.control) reading += ::CONTROL;
  if (chord.shift) reading += ::SHIFT;
  if (chord.alt) reading += ::ALT;
  return reading;
}

auto arrow(const KEYS::Chord &chord) -> Flag {
  return chord.action >= NATIVE::LEFT && chord.action <= NATIVE::DOWN;
}

auto follows(const KEYS::Chord &one, const KEYS::Chord &next) -> Flag {
  return ::arrow(one) && ::arrow(next) && ::chorded(one) == ::chorded(next);
}

}  // namespace

auto PIXELS::KEYS::spelled(const Row &row, Naming naming) -> String {
  if (!std::string_view(row.held).empty()) return row.held;
  const Chord chord = folded(row.chord);
  const String name = ::named(chord);
  return ::chorded(chord) + (naming == nullptr ? name : naming(name));
}

auto PIXELS::KEYS::spelled(const Vector<Row> &rows, Naming naming) -> String {
  String reading;
  const Row *last = nullptr;
  for (const Row &row : rows) {
    if (last != nullptr && ::follows(last->chord, row.chord))
      reading += ::NEAR + ::named(row.chord);
    else
      reading += (last == nullptr ? "" : ::APART) + spelled(row, naming);
    last = &row;
  }
  return reading;
}
