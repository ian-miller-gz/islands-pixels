// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "../session.hpp"
#include "views.frame.hpp"
#include "views.steps.hpp"
#include "views.wand.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using WAND::asked;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole BEGUN = 105;

void turned() {
  Vector<Whole> waiting;
  for (const auto &[document, now] : asked())
    if (!now.work) waiting.push_back(document);
  for (const Whole document : waiting)
    if (SELECTION::vacant(document)) WAND::begin(document);
  for (auto &[document, now] : asked()) ++now.frames;
}

void told(const DOCUMENTS::Told &told) {
  const auto found = asked().find(told.document);
  if (found == asked().end()) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(told.document);
  if (PICTURE::place(picture, found->second.layer) == NONE)
    return void(WAND::withdraw(told.document));
  if (told.edit.kind != PICTURE::FRAMED) return;
  const Integer sign = told.way == DOCUMENTS::UNDONE ? 1 : -1;
  found->second.at.x += sign * told.edit.corner.x;
  found->second.at.y += sign * told.edit.corner.y;
}

auto front() -> Whole { return DOCUMENTS::GET::front(); }

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = WAND::NAME, .stage = TURN, .rank = ::BEGUN, .turn = ::turned}) &&
  DOCUMENTS::offer(
    {.name = WAND::NAME,
     .told = ::told,
     .closed = [](Whole document) { asked().erase(document); }}) &&
  STEPS::offer(
    STEPS::Step{
      .name = WAND::NAME,
      .rank = STEPS::PULL,
      .escape = [] { return WAND::withdraw(::front()); },
      .stands = [] { return WAND::GET::working(::front()); }});

}  // namespace
