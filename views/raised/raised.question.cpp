// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.question.hpp"

#include <algorithm>
#include <iterator>

#include "raised.menu.hpp"
#include "raised.question.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

STRING::Hot name = "";
RAISED::Hung hung;
QUESTION::Question asked;
Map<String, Whole> answers;

void answered(Whole answer) {
  ::answers[::name] = answer;
  ::name = "";
  ::hung.box = {};
}

void laid() {
  const GUI::Extent size = QUESTION::size(::asked);
  RAISED::hang(::hung, size.w, size.h);
  QUESTION::lay(::asked);
}

auto clicked() -> Whole {
  const GUI::Handle page = FACE::GET::page(QUESTION::PAGE);
  for (Whole button = 0; button < ::asked.answers.size(); ++button)
    if (GUI::GET::clicked(page, QUESTION::BUTTONS[button])) return button;
  return NONE;
}

}  // namespace

void PIXELS::VIEWS::QUESTION::raise(
  STRING::Hot whose, const Question &question, const RAISED::Control &at) {
  if (question.answers.empty()) return;
  leave();
  MENU::lower();
  RAISED::close();
  ::answers.erase(whose);
  ::name = whose;
  ::asked = question;
  ::asked.answers.resize(std::min(question.answers.size(), std::size(BUTTONS)));
  RAISED::hang(::hung, at, RAISED::BESIDE);
  ::laid();
}

auto PIXELS::VIEWS::QUESTION::taken(STRING::Hot whose) -> Whole {
  const auto answer = ::answers.extract(whose);
  return answer.empty() ? NONE : answer.mapped();
}

auto PIXELS::VIEWS::QUESTION::turn(const RAISED::Press &press) -> Flag {
  if (*::name == '\0') return false;
  if (const Whole button = ::clicked(); button != NONE)
    ::answered(button);
  else if (RAISED::outside(::hung, press))
    leave();
  else
    ::laid();
  return true;
}

void PIXELS::VIEWS::QUESTION::leave() {
  if (*::name != '\0') ::answered(::asked.answers.size() - 1);
}

void PIXELS::VIEWS::QUESTION::enter() {
  const Whole last = ::asked.answers.size() - 1;
  RAISED::press(FACE::GET::page(PAGE), BUTTONS[std::min(::asked.enter, last)]);
}

auto PIXELS::VIEWS::QUESTION::box() -> ROOM::Box { return ::hung.box; }

auto PIXELS::VIEWS::QUESTION::GET::standing() -> STRING::Hot { return ::name; }
