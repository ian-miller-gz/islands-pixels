// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Mask;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "wand", REGION = "region", EVERY = "every";
constexpr STRING::Hot TOLD = "wand [region | every <x> <y>]";
constexpr STRING::Hot TOLERANCE = "wand tolerance <0 to 255>";
constexpr Whole X = 2, Y = 3, COUNT = 4, NUMBER = 2;
constexpr Float MIDDLE = 0.5f;

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[tolerance, every, corners, shown] = WAND::GET::choice();
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  const PICTURE::Selection &standing = document.picture.selection;
  const Mask mask = standing ? *standing : Mask{document.picture.size, {}};
  session.print(
    std::format(
      "wand {} tolerance {} {} {} pixels {} edits {} digest {:08x} working {}",
      every ? ::EVERY : ::REGION, tolerance, corners ? "corners" : "sides",
      shown ? "shown" : "aimed", PICTURE::count(mask), document.history.count,
      PICTURE::digest(mask), WAND::GET::working(front) ? "yes" : "no"));
}

void worked(SHELL::Session &session) {
  const auto &[frames, seconds] = WAND::GET::told();
  session.print(
    std::format(
      "wand work {} frames {} seconds {:.4f}",
      WAND::GET::working(DOCUMENTS::GET::front()) ? "stands" : "rests", frames,
      seconds));
}

template <Flag ALL>
void pressed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::COUNT) return COMMANDS::refused(session, ::TOLD);
  ROSTER::take(WAND::NAME);
  WAND::Choice choice = WAND::GET::choice();
  choice.every = ALL;
  WAND::choose(choice);
  const VIEWPORT::Point at{
    Float(STRING::number<Integer>(said[::X])) + ::MIDDLE,
    Float(STRING::number<Integer>(said[::Y])) + ::MIDDLE};
  if (!PRESS::feed({at}, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

void tolerated(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::NUMBER + 1)
    return COMMANDS::refused(session, ::TOLERANCE);
  WAND::Choice choice = WAND::GET::choice();
  choice.tolerance = STRING::number<Whole>(said[::NUMBER]);
  WAND::choose(choice);
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::TOLD, ::told}) &&
  COMMANDS::offer({::NAME, ::REGION, ::TOLD, ::pressed<false>}) &&
  COMMANDS::offer({::NAME, ::EVERY, ::TOLD, ::pressed<true>}) &&
  COMMANDS::offer({::NAME, "tolerance", ::TOLERANCE, ::tolerated}) &&
  COMMANDS::offer({::NAME, "work", "Prints how long a search took", ::worked});

}  // namespace
