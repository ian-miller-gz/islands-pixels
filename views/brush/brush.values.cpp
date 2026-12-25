// SPDX-License-Identifier: AGPL-3.0-or-later
#include "brush.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::VALUES::parted;

template <const STRING::Hot &TOOL>
struct Kept {
  static auto get() -> BRUSH::Choice { return BRUSH::GET::choice(TOOL); }
  static void set(const BRUSH::Choice &choice) { BRUSH::choose(TOOL, choice); }
  static void parts(BRUSH::Choice &choice, auto &visit) {
    constexpr Whole KINDS = TOOLS::PATTERN::KINDS - 1;
    constexpr Whole LEVELS = TOOLS::PATTERN::SIDE * TOOLS::PATTERN::SIDE;
    visit("size", choice.tip.size, 1, TOOLS::BRUSH::MOST);
    visit("round", choice.tip.round, 0, 1);
    visit("corner", choice.corner, 0, 1);
    visit("pattern", choice.pattern, 0, KINDS);
    visit("level", choice.level, 1, LEVELS);
    visit("both", choice.both, 0, 1);
  }
};

const Flag filed =
  SESSION::VALUES::offer(parted<::Kept<BRUSH::PENCIL>>("tool.pencil")) &&
  SESSION::VALUES::offer(parted<::Kept<BRUSH::WIDE>>("tool.brush")) &&
  SESSION::VALUES::offer(parted<::Kept<BRUSH::ERASER>>("tool.eraser"));

}  // namespace
