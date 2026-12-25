// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"
#include "brush.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr RAISED::Control BUTTON = {"tools", BRUSH::SHAPE};
constexpr STRING::Hot CHOSEN = "selected", REST = "entry";

struct Shape {
  STRING::Hot button = "";
  Flag round = true;
};
constexpr Shape SHAPES[] = {{"brush.round", true}, {"brush.square", false}};

void turned() {
  if (*BRUSH::GET::hand() == '\0') return RAISED::lower();
  const GUI::Handle page = RAISED::GET::page();
  BRUSH::Choice choice = BRUSH::GET::choice();
  for (const auto &[button, round] : ::SHAPES)
    if (GUI::GET::clicked(page, button)) choice.tip.round = round;
  BRUSH::patterned(page, choice);
  BRUSH::choose(BRUSH::GET::hand(), choice);
  for (const auto &[button, round] : ::SHAPES)
    GUI::set(
      page, button, GUI::Style{round == choice.tip.round ? ::CHOSEN : ::REST});
}

const Flag filed = RAISED::offer(
  {.name = BRUSH::WINDOW,
   .panel = "brush.window",
   .title = "brush.title",
   .first = "brush.round",
   .lets = true,
   .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::BRUSH::raise() { RAISED::raise(WINDOW, ::BUTTON); }
