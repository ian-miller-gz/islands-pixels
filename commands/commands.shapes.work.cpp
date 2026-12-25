// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"
#include "commands.ink.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot NAME = "shape", INK = "shape ink <#rrggbbaa>";
constexpr STRING::Hot GROWN = "shape grown <least> <most> <samples>";
constexpr Whole COLOUR = 2, LEAST = 2, MOST = 3, SAMPLES = 4, COUNT = 5;
constexpr Float MIDDLE = 0.5f;

void worked(SHELL::Session &session) {
  const SHAPES::Told &told = SHAPES::GET::told();
  session.print(
    std::format(
      "shape work {} laid {} frames {} seconds {:.4f} owed {}",
      told.stands ? "stands" : "rests", DRAFT::GET::told().laid, told.frames,
      told.seconds, DRAFT::GET::owed()));
}

void inked(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const auto colour = COMMANDS::inked(said.back());
  if (said.size() != ::COLOUR + 1 || !colour)
    return COMMANDS::refused(session, ::INK);
  SESSION::COLOURS::first(*colour);
}

void grown(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::COUNT) return COMMANDS::refused(session, ::GROWN);
  const Float least = Float(STRING::number<Whole>(said[::LEAST]));
  const Float most = Float(STRING::number<Whole>(said[::MOST]));
  const Whole samples = STRING::number<Whole>(said[::SAMPLES]);
  Vector<VIEWPORT::Point> places{{::MIDDLE, ::MIDDLE}};
  for (Whole sample = 1; sample <= samples; ++sample) {
    const Float part = Float(sample) / Float(samples);
    const Float side = least + (most - least) * part - ::MIDDLE;
    places.push_back({side, side});
  }
  if (!PRESS::feed(places, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

const Flag filed =
  COMMANDS::offer({::NAME, "ink", ::INK, ::inked}) &&
  COMMANDS::offer({::NAME, "grown", ::GROWN, ::grown}) &&
  COMMANDS::offer({::NAME, "work", "Prints how long a figure took", ::worked});

}  // namespace
