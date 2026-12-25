// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "shapes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::VALUES::parted;

template <const STRING::Hot &TOOL>
struct Kept {
  static auto get() -> SHAPES::Choice { return SHAPES::GET::choice(TOOL); }
  static void set(const SHAPES::Choice &choice) {
    SHAPES::choose(TOOL, choice);
  }
  static void parts(SHAPES::Choice &choice, auto &visit) {
    visit("size", choice.pen.size, 1, SHAPES::MOST);
    visit("filled", choice.pen.filled, 0, 1);
    visit("even", choice.rule.even, 0, 1);
    visit("centred", choice.rule.centred, 0, 1);
  }
};

const Flag filed =
  SESSION::VALUES::offer(parted<::Kept<SHAPES::LINE>>("tool.line")) &&
  SESSION::VALUES::offer(parted<::Kept<SHAPES::RECTANGLE>>("tool.rectangle")) &&
  SESSION::VALUES::offer(parted<::Kept<SHAPES::ELLIPSE>>("tool.ellipse"));

}  // namespace
