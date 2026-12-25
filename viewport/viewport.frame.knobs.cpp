// SPDX-License-Identifier: AGPL-3.0-or-later
#include "viewport.frame.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWPORT;
using FRAME::KNOB;

constexpr Float HALF = 0.5f;
constexpr Float ROOM = 3.0f * KNOB;

struct Three {
  Float first = 0.0f, middle = 0.0f, last = 0.0f;
  Flag room = false;
};

auto three(Integer corner, Whole side, Float unit) -> Three {
  const Float from = Float(corner), wide = Float(side), knob = KNOB * unit;
  const Flag narrow = wide < FRAME::NARROW * unit;
  const Float out = narrow ? knob : knob * ::HALF;
  return {
    from - out, from + (wide - knob) * ::HALF, from + wide + out - knob,
    wide >= ::ROOM * unit};
}

auto knob(Float x, Float y, Float side) -> Window {
  return {{x, y}, {x + side, y + side}};
}

}  // namespace

auto PIXELS::VIEWPORT::FRAME::knobs(const Frame &frame, Float unit)
  -> std::array<Window, KNOBS> {
  const Three x = ::three(frame.x, frame.w, unit);
  const Three y = ::three(frame.y, frame.h, unit);
  const Float side = KNOB * unit;
  const Float wide = x.room ? side : 0.0f, high = y.room ? side : 0.0f;
  return {
    {::knob(x.first, y.first, side), ::knob(x.last, y.first, side),
     ::knob(x.first, y.last, side), ::knob(x.last, y.last, side),
     ::knob(x.middle, y.first, wide), ::knob(x.first, y.middle, high),
     ::knob(x.last, y.middle, high), ::knob(x.middle, y.last, wide)}};
}
