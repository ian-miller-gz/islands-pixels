// SPDX-License-Identifier: AGPL-3.0-or-later
#include "keys.hpp"

namespace {

constexpr Whole BLANK = ' ', LAST = '~';

}  // namespace

auto PIXELS::KEYS::plain(const Chord &chord) -> Flag {
  return chord.action == INPUT::KEYS::TEXT && !chord.control &&
         chord.code > ::BLANK && chord.code <= ::LAST;
}

auto PIXELS::KEYS::repeated(const Chord &chord, const Board &board) -> Flag {
  const Flag told =
    chord.action == INPUT::KEYS::TEXT || chord.action == INPUT::KEYS::HOTKEY;
  return told && !board.pressed && board.held;
}

auto PIXELS::KEYS::acts(const Row &row, Flag repeated) -> Flag {
  return !repeated || row.repeats;
}
