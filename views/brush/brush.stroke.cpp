// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "../../views.hpp"
#include "brush.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using BRUSH::stroke;

constexpr PICTURE::Colour CLEARING = {.alpha = PIXELS::PALETTE::WHOLE};

auto is(STRING::Hot tool) -> Flag {
  return std::string_view(BRUSH::GET::hand()) == tool;
}

auto inked(const BRUSH::Choice &choice) -> TOOLS::Ink {
  const Flag erase = ::is(BRUSH::ERASER);
  return {
    .first = erase ? ::CLEARING : SESSION::COLOURS::GET::first(),
    .erase = erase,
    .second = SESSION::COLOURS::GET::second(),
    .pattern = TOOLS::PATTERN::rows(choice.pattern, choice.level),
    .both = choice.both && !erase};
}

auto waits() -> Flag { return stroke().document != 0 && stroke().released; }

const Flag filed = STEPS::offer(
  STEPS::Step{
    .name = "brush",
    .rank = STEPS::PULL,
    .escape = [] { return ::waits() && BRUSH::drop(); },
    .stands = ::waits});

}  // namespace

auto PIXELS::VIEWS::BRUSH::stroke() -> Stroke & {
  static Stroke one;
  return one;
}

void PIXELS::VIEWS::BRUSH::begin(Whole document, Flag straight) {
  const Choice &choice = GET::choice();
  stroke() = {
    .document = document,
    .ink = ::inked(choice),
    .path = {.tip = choice.tip, .corner = choice.corner && ::is(PENCIL)},
    .straight = straight};
}

void PIXELS::VIEWS::BRUSH::reach(VIEWPORT::Point at) {
  Stroke &now = stroke();
  if (now.document == 0) return;
  if (now.points.empty() || now.points.back() != at) now.points.push_back(at);
}

void PIXELS::VIEWS::BRUSH::release() { stroke().released = true; }

auto PIXELS::VIEWS::BRUSH::drop() -> Flag {
  const Stroke last = std::exchange(stroke(), {});
  if (last.opened) DRAFT::drop();
  return last.document != 0;
}

auto PIXELS::VIEWS::BRUSH::GET::standing() -> Flag {
  return stroke().document != 0;
}
