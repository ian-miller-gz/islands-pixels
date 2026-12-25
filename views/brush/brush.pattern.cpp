// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../../views.hpp"
#include "brush.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using BRUSH::Choice;

constexpr STRING::Hot WINDOW = "brush.window", LEVEL = "brush.level";
constexpr STRING::Hot BOTH = "brush.both";
constexpr STRING::Hot LEVELLED[] = {
  "brush.patterns", "brush.level", "brush.level.bar", "brush.level.name"};
constexpr STRING::Hot PAIRED[] = {"brush.both", "brush.both.name"};
constexpr PATTERNS::Row ROW = {
  .id = "brush.patterns",
  .mark = "mark.square",
  .tooltip = "brush.solid.tooltip"};
constexpr Float THIN = 72.0f, CLEARS = 128.0f, WHOLE = 156.0f;

void levelled(GUI::Handle page, Choice &choice) {
  const Integer most = Integer(TOOLS::PATTERN::levels(choice.pattern));
  const Integer given = NUMBER::given(page, ::LEVEL, Integer(choice.level));
  if (choice.pattern != BRUSH::SOLID)
    choice.level = Whole(std::clamp(given, Integer{1}, most));
  if (GUI::GET::committed(page, ::LEVEL)) GUI::edit(page, "");
}

void written(GUI::Handle page, const Choice &choice) {
  const Whole most = TOOLS::PATTERN::levels(choice.pattern);
  const Flag idle = choice.pattern == BRUSH::SOLID;
  NUMBER::write(page, {::LEVEL, Integer(choice.level), 1, Integer(most)});
  CELLS::dim(page, ::LEVEL, idle);
  CELLS::dim(page, ::BOTH, idle);
  CELLS::tick(page, ::BOTH, choice.both);
}

void shown(GUI::Handle page, Flag patterned, Flag pair) {
  for (const STRING::Hot id : ::LEVELLED)
    GUI::set(page, id, GUI::Visibility{patterned});
  for (const STRING::Hot id : ::PAIRED)
    GUI::set(page, id, GUI::Visibility{pair});
  GUI::Extent room = GUI::GET::extent(page, ::WINDOW);
  room.h = pair ? ::WHOLE : patterned ? ::CLEARS : ::THIN;
  GUI::set(page, ::WINDOW, room);
}

}  // namespace

void PIXELS::VIEWS::BRUSH::patterned(GUI::Handle page, Choice &choice) {
  const std::string_view hand = GET::hand();
  const Flag thin = hand == PENCIL;
  ::shown(page, !thin, !thin && hand != ERASER);
  if (thin) return;
  const PATTERNS::Kind kind = PATTERNS::turn(page, ::ROW, choice.pattern);
  if (kind != choice.pattern) choice.level = PATTERNS::half(kind);
  choice.pattern = kind;
  ::levelled(page, choice);
  if (kind != SOLID) choice.both = CELLS::ticked(page, ::BOTH, choice.both);
  ::written(page, choice);
}
