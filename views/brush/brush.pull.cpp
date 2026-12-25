// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"
#include "brush.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PRESS::Pull;

auto wants(const Pull &pull) -> Flag {
  return *BRUSH::GET::hand() != '\0' && !pull.alt && !BRUSH::GET::standing();
}

void turned(const Pull &pull) {
  if (pull.opened) {
    BRUSH::begin(pull.document, pull.shift);
    BRUSH::reach(pull.from);
  }
  BRUSH::reach(pull.to);
  if (pull.closed) BRUSH::release();
}

const Flag filed = PRESS::offer(
  {.name = "brush",
   .rank = PRESS::TOOL,
   .wants = ::wants,
   .turn = ::turned,
   .drop = [] { static_cast<void>(BRUSH::drop()); }});

}  // namespace
