// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../../views.hpp"
#include "brush.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using BRUSH::Choice;

constexpr STRING::Hot PAGE = "tools", OPTIONS = "brush.options";
constexpr STRING::Hot SIZE = "brush.size", MARK = "brush.tip.mark";
constexpr STRING::Hot CORNER = "brush.corner";
constexpr STRING::Hot CORNERED[] = {"brush.corner", "brush.corner.name"};
constexpr Float LINE = 28.0f;
constexpr Whole ASKED = 10;

void sized(GUI::Handle page, Choice &choice) {
  const Integer now = Integer(choice.tip.size);
  const Integer given = NUMBER::given(page, ::SIZE, now, NUMBER::RISING);
  choice.tip.size =
    Whole(std::clamp(given, Integer{1}, Integer(TOOLS::BRUSH::MOST)));
}

void written(GUI::Handle page, const Choice &choice, Flag thin) {
  NUMBER::write(
    page, {::SIZE, Integer(choice.tip.size), 1, Integer(TOOLS::BRUSH::MOST),
           NUMBER::RISING});
  GUI::set(page, ::MARK, GUI::Image{BRUSH::mark(choice.tip.round)});
  CELLS::tick(page, ::CORNER, choice.corner);
  for (const STRING::Hot id : ::CORNERED)
    GUI::set(page, id, GUI::Visibility{thin});
  GUI::Extent room = GUI::GET::extent(page, ::OPTIONS);
  room.h = thin ? ::LINE + ::LINE : ::LINE;
  GUI::set(page, ::OPTIONS, room);
}

void turned() {
  const STRING::Hot hand = BRUSH::GET::hand();
  if (*hand == '\0') return;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  Choice choice = BRUSH::GET::choice();
  ::sized(page, choice);
  choice.corner = CELLS::ticked(page, ::CORNER, choice.corner);
  BRUSH::choose(hand, choice);
  ::written(page, choice, std::string_view(hand) == BRUSH::PENCIL);
  if (GUI::GET::clicked(page, BRUSH::SHAPE)) BRUSH::raise();
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::OPTIONS, .stage = TURN, .rank = ::ASKED, .turn = ::turned});

}  // namespace
