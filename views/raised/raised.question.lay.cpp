// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <iterator>
#include <sstream>

#include <common/unicode.hpp>
#include <island/graphics/text/text.hpp>

#include "raised.question.internal.hpp"

namespace {
using namespace PIXELS::VIEWS;
using QUESTION::Question;

constexpr STRING::Hot LINES = "question.text";
constexpr Float WIDE = 320.0f, EDGE = 16.0f, SIZE = 14.0f, AIR = 8.0f;
constexpr Float BUTTON = 72.0f, PAD = 12.0f, DEEP = 28.0f;

auto button(const String &answer) -> Float {
  return std::max(::BUTTON, std::ceil(ROOM::wide(answer, ::SIZE)) + 2 * ::PAD);
}

auto row(const Question &question) -> Float {
  Float wide = 2 * ::EDGE - ::AIR;
  for (const String &answer : question.answers)
    wide += ::button(answer) + ::AIR;
  return wide;
}

auto across(const Question &question) -> Float {
  return std::max(::WIDE, ::row(question));
}

auto columns(const Question &question) -> Whole {
  const Float room = ::across(question) - 2 * ::EDGE;
  return Whole(room / ROOM::wide(" ", ::SIZE));
}

auto lines(const String &text, Whole columns) -> Whole {
  std::istringstream stream(text);
  Whole lines = 1, filled = 0;
  for (String part; stream >> part;) {
    const Whole wide = UNICODE::columns(part);
    const Whole next = filled == 0 ? wide : filled + 1 + wide;
    if (filled != 0 && next > columns) ++lines;
    filled = filled != 0 && next > columns ? wide : next;
  }
  return lines;
}

auto deep(const Question &question) -> Float {
  const Float line = GFX::TEXT::GET::line(::SIZE / GFX::TEXT::EM);
  return std::ceil(line * Float(::lines(question.text, ::columns(question))));
}

void said(GUI::Handle page, const Question &question) {
  const Float wide = ::across(question) - 2 * ::EDGE;
  GUI::set(page, ::LINES, GUI::Extent{wide, ::deep(question)});
  GUI::set(page, ::LINES, GUI::Wrap{::columns(question)});
  GUI::set(page, ::LINES, GUI::Text{question.text});
}

void answer(
  GUI::Handle page, const Question &question, Whole at, const ROOM::Box &box) {
  const STRING::Hot button = QUESTION::BUTTONS[at];
  GUI::set(page, button, GUI::Position{box.x, box.y});
  GUI::set(page, button, GUI::Extent{box.w, box.h});
  GUI::set(page, button, GUI::Text{question.answers[at]});
  GUI::set(page, button, GUI::Style{at == question.enter ? "call" : "place"});
}

}  // namespace

auto PIXELS::VIEWS::QUESTION::size(const Question &question) -> GUI::Extent {
  return {::across(question), 3 * ::EDGE + ::deep(question) + ::DEEP};
}

void PIXELS::VIEWS::QUESTION::lay(const Question &question) {
  const GUI::Handle page = FACE::GET::page(PAGE);
  const GUI::Extent whole = size(question);
  ::said(page, question);
  Float x = whole.w - ::row(question) + ::EDGE;
  const Float y = whole.h - ::EDGE - ::DEEP;
  for (Whole at = 0; at < std::size(BUTTONS); ++at) {
    const Flag stands = at < question.answers.size();
    GUI::set(page, BUTTONS[at], GUI::Visibility{stands});
    if (!stands) continue;
    const Float wide = ::button(question.answers[at]);
    ::answer(page, question, at, {x, y, wide, ::DEEP});
    x += wide + ::AIR;
  }
}
