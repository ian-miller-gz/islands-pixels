// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWPORT::Point;

constexpr STRING::Hot NAME = "selection";
constexpr STRING::Hot PULL = "selection pull <tool> <x> <y> [<x> <y>...]";
constexpr STRING::Hot GROWN = "selection grown <tool> <samples>";
constexpr Whole TOOL = 2, FIRST = 3, PAIR = 2, COUNT = 4;
constexpr Float MIDDLE = 0.5f;

void fed(SHELL::Session &session, const Vector<Point> &places) {
  ROSTER::take(session.arguments[::TOOL].c_str());
  if (!SELECTION::GET::picks())
    return COMMANDS::refused(session, "no tool that selects");
  if (!PRESS::feed(places, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

void pulled(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::FIRST || (said.size() - ::FIRST) % ::PAIR != 0)
    return COMMANDS::refused(session, ::PULL);
  Vector<Point> places;
  for (Whole at = ::FIRST; at < said.size(); at += ::PAIR)
    places.push_back(
      {Float(STRING::number<Integer>(said[at])) + ::MIDDLE,
       Float(STRING::number<Integer>(said[at + 1])) + ::MIDDLE});
  ::fed(session, places);
}

void grown(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (said.size() != ::COUNT) return COMMANDS::refused(session, ::GROWN);
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto [w, h] = SESSION::DOCUMENTS::GET::picture(front).size;
  const Whole samples = STRING::number<Whole>(said.back());
  Vector<Point> places{{::MIDDLE, ::MIDDLE}};
  for (Whole sample = 1; sample <= samples; ++sample) {
    const Float part = Float(sample) / Float(samples);
    places.push_back({part * Float(w) - ::MIDDLE, part * Float(h) - ::MIDDLE});
  }
  ::fed(session, places);
}

const Flag filed = COMMANDS::offer({::NAME, "pull", ::PULL, ::pulled}) &&
                   COMMANDS::offer({::NAME, "grown", ::GROWN, ::grown});

}  // namespace
