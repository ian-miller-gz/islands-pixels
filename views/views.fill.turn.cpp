// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "views.fill.internal.hpp"
#include "views.frame.hpp"
#include "views.piece.hpp"
#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using FILL::asked;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole BEGUN = 105;

auto vacant(Whole document) -> Flag {
  return PIECE::GET::idle(document) && DOCUMENTS::ready(document);
}

void turned() {
  Vector<Whole> waiting;
  for (const auto &[document, now] : asked())
    if (!now.work) waiting.push_back(document);
  for (const Whole document : waiting)
    if (::vacant(document)) FILL::begin(document);
  for (auto &[document, now] : asked()) ++now.frames;
}

void told(const DOCUMENTS::Told &told) {
  const auto found = asked().find(told.document);
  if (told.edit.kind != PICTURE::FRAMED || found == asked().end()) return;
  const Integer sign = told.way == DOCUMENTS::UNDONE ? 1 : -1;
  found->second.at.x += sign * told.edit.corner.x;
  found->second.at.y += sign * told.edit.corner.y;
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = FILL::NAME, .stage = TURN, .rank = ::BEGUN, .turn = ::turned}) &&
  DOCUMENTS::offer(
    {.name = FILL::NAME,
     .told = ::told,
     .closed = [](Whole document) { asked().erase(document); }}) &&
  STEPS::offer(
    STEPS::Step{
      .name = FILL::NAME,
      .rank = STEPS::PULL,
      .escape = FILL::withdraw,
      .stands = [] { return FILL::GET::working(DOCUMENTS::GET::front()); }});

}  // namespace
