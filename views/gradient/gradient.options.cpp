// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "gradient.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GRADIENT::Choice;
namespace RAMPS = TOOLS::GRADIENT;

constexpr STRING::Hot PAGE = "tools", STEPS = "gradient.steps";
constexpr STRING::Hot REGION = "gradient.region";
constexpr STRING::Hot CHOSEN = "selected", REST = "place";
constexpr PATTERNS::Row ROW = {.id = "gradient.patterns", .smooth = true};
constexpr Whole ASKED = 10;

struct Shape {
  STRING::Hot button = "";
  RAMPS::Form form = RAMPS::LINEAR;
};
constexpr Shape SHAPES[] = {
  {"gradient.linear", RAMPS::LINEAR}, {"gradient.radial", RAMPS::RADIAL}};

void formed(GUI::Handle page, Choice &choice) {
  const Flag ours = FACE::GET::over() == page;
  for (const auto &[button, form] : ::SHAPES)
    if (ours && GUI::GET::clicked(page, button)) choice.form = form;
  for (const auto &[button, form] : ::SHAPES)
    GUI::set(page, button, GUI::Style{form == choice.form ? ::CHOSEN : ::REST});
}

void stepped(GUI::Handle page, Choice &choice) {
  const Flag idle = choice.pattern == TOOLS::PATTERN::SMOOTH;
  const Integer given = NUMBER::given(page, ::STEPS, Integer(choice.steps));
  if (!idle)
    choice.steps =
      Whole(std::clamp(given, Integer(RAMPS::LEAST), Integer(RAMPS::MOST)));
  NUMBER::write(
    page, {::STEPS, Integer(choice.steps), Integer(RAMPS::LEAST),
           Integer(RAMPS::MOST)});
  CELLS::dim(page, ::STEPS, idle);
}

void turned() {
  if (std::string_view(ROSTER::GET::hand().name) != GRADIENT::NAME) return;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  Choice choice = GRADIENT::GET::choice();
  ::formed(page, choice);
  choice.pattern = PATTERNS::turn(page, ::ROW, choice.pattern);
  ::stepped(page, choice);
  choice.region = CELLS::ticked(page, ::REGION, choice.region);
  CELLS::tick(page, ::REGION, choice.region);
  GRADIENT::choose(choice);
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "gradient.options",
    .stage = TURN,
    .rank = ::ASKED,
    .turn = ::turned});

}  // namespace
