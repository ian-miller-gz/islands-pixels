// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"
#include "commands.spiral.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWPORT::Point;

constexpr STRING::Hot NAME = "stroke";
constexpr STRING::Hot TOLD = "stroke <x> <y> [<x> <y>...]";
constexpr STRING::Hot SPIRAL = "stroke spiral <samples> <apart>";
constexpr Whole FIRST = 1, PAIR = 2, SAMPLES = 2, APART = 3, COUNT = 4;
constexpr Float MIDDLE = 0.5f;

void fed(SHELL::Session &session, const Vector<Point> &places) {
  if (!PRESS::feed(places, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

void given(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::PAIR || said.size() % ::PAIR != ::FIRST)
    return COMMANDS::refused(session, ::TOLD);
  Vector<Point> places;
  for (Whole at = ::FIRST; at < said.size(); at += ::PAIR)
    places.push_back(
      {Float(STRING::number<Integer>(said[at])) + ::MIDDLE,
       Float(STRING::number<Integer>(said[at + 1])) + ::MIDDLE});
  ::fed(session, places);
}

void turned(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole samples =
    said.size() == ::COUNT ? STRING::number<Whole>(said[::SAMPLES]) : 0;
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (samples == 0) return COMMANDS::refused(session, ::SPIRAL);
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const Whole tip = BRUSH::GET::choice().tip.size;
  const Float half = Float(tip) / 2.0f;
  COMMANDS::Spiral spiral = COMMANDS::spiral(
    SESSION::DOCUMENTS::GET::picture(front).size, tip,
    STRING::number<Whole>(said[::APART]));
  Vector<Point> places;
  while (places.size() < samples) {
    const auto [x, y] = COMMANDS::next(spiral);
    places.push_back({Float(x) + half, Float(y) + half});
  }
  ::fed(session, places);
}

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::given}) &&
                   COMMANDS::offer({::NAME, "spiral", ::SPIRAL, ::turned});

}  // namespace
