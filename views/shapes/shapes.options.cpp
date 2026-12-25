// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../../text.hpp"
#include "shapes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SHAPES::Choice;

constexpr STRING::Hot PAGE = "tools", OPTIONS = "shape.options";
constexpr STRING::Hot SIZE = "shape.size";
constexpr STRING::Hot OUTLINE = "shape.outline", FILLED = "shape.filled";
constexpr STRING::Hot EVEN = "shape.even", CENTRED = "shape.centred";
constexpr STRING::Hot NAMED = "shape.even.name", HINTED = "shape.even.hint";
constexpr STRING::Hot SQUARE = "shape.square", TOLD = "shape.square.tooltip";
constexpr STRING::Hot CHOSEN = "selected", REST = "place";
constexpr Float LINE = 28.0f, SEAT = 29.0f, NAME = 32.0f;
constexpr Whole ASKED = 10;

struct Switch {
  STRING::Hot id = "", name = "";
  Flag TOOLS::SHAPE::Rule::*held = nullptr;
};
constexpr Switch SWITCHES[] = {
  {::EVEN, ::NAMED, &TOOLS::SHAPE::Rule::even},
  {::CENTRED, "shape.centred.name", &TOOLS::SHAPE::Rule::centred}};

void sized(GUI::Handle page, Choice &choice) {
  Whole &size = choice.pen.size;
  const Integer given =
    NUMBER::given(page, ::SIZE, Integer(size), NUMBER::RISING);
  if (!choice.pen.filled)
    size = Whole(std::clamp(given, Integer{1}, Integer(SHAPES::MOST)));
  NUMBER::write(
    page, {::SIZE, Integer(size), 1, Integer(SHAPES::MOST), NUMBER::RISING});
  CELLS::dim(page, ::SIZE, choice.pen.filled);
}

void paired(GUI::Handle page, Choice &choice) {
  Flag &filled = choice.pen.filled;
  const Flag ours = FACE::GET::over() == page;
  if (ours && GUI::GET::clicked(page, ::OUTLINE)) filled = false;
  if (ours && GUI::GET::clicked(page, ::FILLED)) filled = true;
  GUI::set(page, ::OUTLINE, GUI::Style{filled ? ::REST : ::CHOSEN});
  GUI::set(page, ::FILLED, GUI::Style{filled ? ::CHOSEN : ::REST});
}

void ruled(GUI::Handle page, Choice &choice, Flag line) {
  Float down = line ? 0.0f : ::LINE;
  for (const STRING::Hot id : {::OUTLINE, ::FILLED})
    GUI::set(page, id, GUI::Visibility{!line});
  for (const auto &[id, name, held] : ::SWITCHES) {
    Flag &on = choice.rule.*held;
    on = CELLS::ticked(page, id, on);
    CELLS::tick(page, id, on);
    GUI::set(
      page, id, GUI::Position{GUI::GET::position(page, id).x, down + ::SEAT});
    GUI::set(
      page, name,
      GUI::Position{GUI::GET::position(page, name).x, down + ::NAME});
    down += ::LINE;
  }
  GUI::Extent room = GUI::GET::extent(page, ::OPTIONS);
  room.h = down + ::LINE;
  GUI::set(page, ::OPTIONS, room);
}

void turned() {
  const std::string_view hand = SHAPES::GET::hand();
  if (hand.empty()) return;
  const Flag line = hand == SHAPES::LINE;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  Choice choice = SHAPES::GET::choice();
  ::paired(page, choice);
  ::sized(page, choice);
  ::ruled(page, choice, line);
  GUI::set(
    page, ::NAMED, GUI::Text{PIXELS::TEXT::get(line ? ::NAMED : ::SQUARE)});
  GUI::set(
    page, ::HINTED, GUI::Text{PIXELS::TEXT::get(line ? ::HINTED : ::TOLD)});
  SHAPES::choose(SHAPES::GET::hand(), choice);
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::OPTIONS, .stage = TURN, .rank = ::ASKED, .turn = ::turned});

}  // namespace
