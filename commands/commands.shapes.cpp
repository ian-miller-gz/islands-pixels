// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SHAPES::Choice;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "shape", THICKNESS = "thickness";
constexpr STRING::Hot TOLD =
  "shape [<figure> [thickness <n>] [filled] [even] [centred] [<x> <y> <x> "
  "<y>]]";
constexpr Whole FIGURE = 1, OPTIONS = 2, ENDS = 4;
constexpr Float MIDDLE = 0.5f;

struct Option {
  STRING::Hot name = "";
  auto (*held)(Choice &) -> Flag & = nullptr;
};
const Option NAMED[] = {
  {"filled", [](Choice &one) -> Flag & { return one.pen.filled; }},
  {"even", [](Choice &one) -> Flag & { return one.rule.even; }},
  {"centred", [](Choice &one) -> Flag & { return one.rule.centred; }}};

auto written(Choice choice, Flag line) -> String {
  String text = line || choice.pen.filled ? "" : " outline";
  for (const Option &option : ::NAMED)
    if (option.held(choice)) text += String(" ") + option.name;
  return text;
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const String hand = SHAPES::GET::hand();
  const Choice &choice = SHAPES::GET::choice();
  const TOOLS::SHAPE::Box &extent = SHAPES::GET::told().extent;
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "shape {} thickness {}{} size {}x{} laid {} edits {} digest {:08x}",
      hand.empty() ? "none" : hand, choice.pen.size,
      ::written(choice, hand == SHAPES::LINE), extent.w, extent.h,
      DRAFT::GET::told().laid, document.history.count,
      PICTURE::digest(document.picture)));
}

auto named(const String &said, Choice &choice) -> Flag {
  for (const Option &option : ::NAMED)
    if (said == option.name) return option.held(choice) = true;
  return false;
}

auto chosen(const Vector<String> &said, Whole &at) -> Choice {
  Choice choice;
  for (; at < said.size(); ++at) {
    if (::named(said[at], choice)) continue;
    if (said[at] != ::THICKNESS || at + 1 == said.size()) break;
    choice.pen.size = STRING::number<Whole>(said[++at]);
  }
  return choice;
}

auto placed(const Vector<String> &said, Whole at) -> VIEWPORT::Point {
  return {
    Float(STRING::number<Integer>(said[at])) + ::MIDDLE,
    Float(STRING::number<Integer>(said[at + 1])) + ::MIDDLE};
}

void pulled(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == 1) return ::told(session);
  Whole at = ::OPTIONS;
  const Choice choice = ::chosen(said, at);
  if (at != said.size() && at + ::ENDS != said.size())
    return COMMANDS::refused(session, ::TOLD);
  ROSTER::take(said[::FIGURE].c_str());
  if (said[::FIGURE] != SHAPES::GET::hand())
    return COMMANDS::refused(session, ::TOLD);
  SHAPES::choose(said[::FIGURE], choice);
  if (at == said.size()) return;
  if (!PRESS::feed({::placed(said, at), ::placed(said, at + 2)}, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::pulled});

}  // namespace
