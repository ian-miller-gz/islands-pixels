// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "keys.hpp"

namespace {
using namespace PIXELS::KEYS;
namespace NATIVE = INPUT::KEYS;

constexpr std::string_view CHORDED = ",1234";
constexpr Whole FIRST = 9, LAST = 11;
constexpr Whole PAIR = 2;

auto letter(Whole code) -> Flag {
  return (code >= 'A' && code <= 'Z') || (code >= 'a' && code <= 'z');
}

auto struck(const Row &row) -> Flag {
  const Flag none = row.chord.action == NATIVE::TEXT && row.chord.code == 0;
  return !none && std::string_view(row.held).empty();
}

auto barred(const Chord &chord) -> Flag {
  if (chord.alt) return true;
  if (chord.action == NATIVE::HOTKEY)
    return chord.code >= ::FIRST && chord.code <= ::LAST;
  if (chord.action != NATIVE::TEXT) return false;
  if (!chord.control) return chord.shift && ::letter(chord.code);
  return !::letter(chord.code) && !::CHORDED.contains(Char(chord.code));
}

auto apart(const Row &one, const Row &other) -> Flag {
  const std::string_view here = one.view, there = other.view;
  return !here.empty() && !there.empty() && here != there;
}

}  // namespace

auto PIXELS::KEYS::clashes(const Vector<Row> &rows) -> Vector<Row> {
  Vector<Row> told, before;
  for (const Row &row : rows) {
    if (!::struck(row)) continue;
    Whole others = 0;
    Flag taken = false;
    for (const Row &one : before) {
      if (folded(one.chord) != folded(row.chord) || ::apart(one, row)) continue;
      ++others;
      taken = taken || !one.shared || !row.shared;
    }
    if (::barred(row.chord) || taken || others >= ::PAIR) told.push_back(row);
    before.push_back(row);
  }
  return told;
}
