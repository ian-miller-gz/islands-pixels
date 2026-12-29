// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "keys.hpp"

namespace {

constexpr Whole BLANK = ' ', LAST = '~';
constexpr Whole FIRST_SMALL = 'a', LAST_SMALL = 'z', RISE = 'a' - 'A';

}  // namespace

auto PIXELS::KEYS::folded(const Chord &chord) -> Chord {
  Chord fold = chord;
  if (fold.action != INPUT::KEYS::TEXT) return fold;
  if (fold.code >= ::FIRST_SMALL && fold.code <= ::LAST_SMALL)
    fold.code -= ::RISE;
  const Flag sign = fold.code > ::BLANK && fold.code <= ::LAST;
  if (!fold.control && (sign || fold.code == INPUT::KEYS::TAB))
    fold.shift = false;
  return fold;
}

auto PIXELS::KEYS::met(const Row &row, const Chord &struck) -> Flag {
  const Flag stated =
    row.chord.action != INPUT::KEYS::TEXT || row.chord.code != 0;
  if (!stated || !std::string_view(row.held).empty()) return false;
  return folded(row.chord) == folded(struck);
}
