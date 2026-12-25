// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"
#include "commands.noise.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "fill", REGION = "region", EVERY = "every";
constexpr STRING::Hot TOLD = "fill [region | every <x> <y>]";
constexpr STRING::Hot TOLERANCE = "fill tolerance <0 to 255>";
constexpr Whole X = 2, Y = 3, COUNT = 4, NUMBER = 2, SEED = 7;
constexpr Float MIDDLE = 0.5f;

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[tolerance, every, corners, shown] = FILL::GET::choice();
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "fill {} tolerance {} {} {} laid {} edits {} digest {:08x} working {}",
      every ? ::EVERY : ::REGION, tolerance, corners ? "corners" : "sides",
      shown ? "shown" : "aimed", FILL::GET::told().laid, document.history.count,
      PICTURE::digest(document.picture),
      FILL::GET::working(front) ? "yes" : "no"));
}

void worked(SHELL::Session &session) {
  const auto &[laid, frames, seconds] = FILL::GET::told();
  const Flag stands = FILL::GET::working(DOCUMENTS::GET::front());
  session.print(
    std::format(
      "fill work {} laid {} frames {} seconds {:.4f}",
      stands ? "stands" : "rests", laid, frames, seconds));
}

template <Flag ALL>
void pressed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::COUNT) return COMMANDS::refused(session, ::TOLD);
  ROSTER::take(FILL::NAME);
  FILL::Choice choice = FILL::GET::choice();
  choice.every = ALL;
  FILL::choose(choice);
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
  FILL::Choice choice = FILL::GET::choice();
  choice.tolerance = STRING::number<Whole>(said[::NUMBER]);
  FILL::choose(choice);
}

void noised(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (const String why = COMMANDS::refusal(front); !why.empty())
    return COMMANDS::refused(session, why);
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  PICTURE::Picture after = picture;
  after.layers[place(picture, picture.aimed)].tiles =
    COMMANDS::noise(picture.size, ::SEED, false);
  static_cast<void>(DOCUMENTS::apply(
    front, PICTURE::edit(PICTURE::LAID, picture, std::move(after))));
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::TOLD, ::told}) &&
  COMMANDS::offer({::NAME, ::REGION, ::TOLD, ::pressed<false>}) &&
  COMMANDS::offer({::NAME, ::EVERY, ::TOLD, ::pressed<true>}) &&
  COMMANDS::offer({::NAME, "tolerance", ::TOLERANCE, ::tolerated}) &&
  COMMANDS::offer({::NAME, "work", "Prints how long a fill took", ::worked}) &&
  COMMANDS::offer({::NAME, "noise", "Lays noise on the layer", ::noised});

}  // namespace
