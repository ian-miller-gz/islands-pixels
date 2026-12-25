// SPDX-License-Identifier: AGPL-3.0-or-later
#include <ranges>
#include <string_view>

#include "../../composite.hpp"
#include "pick.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PIXELS::PALETTE::Colour;
using PRESS::Pull;
namespace HANDS = SESSION::COLOURS;

PICK::Pulling now;

auto hidden(const PICTURE::Picture &picture) -> Flag {
  if (!PICK::GET::aimed()) return false;
  const Flag shown = PICTURE::layer(picture, picture.aimed).facts.shown;
  if (!shown) FOOT::note(FOOT::TOLD, "note.hidden");
  return !shown;
}

auto seen(const PICTURE::Picture &picture, PICTURE::Cell cell) -> Colour {
  return PICK::GET::aimed() ? COMPOSITE::aimed(picture, cell)
                            : COMPOSITE::colour(picture, cell);
}

void given(Colour colour) {
  if (!::now.window) return HANDS::first(colour);
  if (COLOUR::GET::standing()) COLOUR::give(colour);
}

void crossed(const PICTURE::Picture &picture, PICTURE::Cell to) {
  const Vector<PICTURE::Cell> cells = PICTURE::line(::now.last, to);
  ::now.last = to;
  for (const PICTURE::Cell cell : cells | std::views::reverse)
    if (const Colour colour = ::seen(picture, cell); colour.alpha != 0)
      return ::given(colour);
}

void begun(const Pull &pull) {
  ::now = {
    .stands = true,
    .region = pull.region,
    .last = VIEWPORT::cell(pull.from),
    .window = COLOUR::GET::standing(),
    .before = COLOUR::GET::now()};
  ::now.old = PICK::worn(::now);
}

void turned(const Pull &pull) {
  const PICTURE::Picture &picture = SURFACE::GET::shown(pull.document);
  if (!::now.stands) {
    if (::hidden(picture)) return static_cast<void>(PRESS::drop());
    ::begun(pull);
  }
  ::crossed(picture, VIEWPORT::cell(pull.to));
  if (pull.closed) ::now.stands = false;
}

void dropped() {
  if (!::now.stands) return;
  ::now.stands = false;
  if (!::now.window) return HANDS::first(::now.old);
  if (COLOUR::GET::standing()) COLOUR::back(::now.before);
}

auto asked(const Pull &pull) -> Flag {
  if (std::string_view(ROSTER::GET::hand().name) != PICK::NAME) return false;
  const PICTURE::Picture &picture = SURFACE::GET::shown(pull.document);
  if (::hidden(picture)) return true;
  const Colour colour = ::seen(picture, VIEWPORT::cell(pull.from));
  if (colour.alpha == 0) return true;
  COLOUR::GET::standing() ? COLOUR::give(colour) : HANDS::second(colour);
  return true;
}

const Flag filed = PRESS::offer(
  {.name = PICK::NAME,
   .rank = PRESS::PICK,
   .wants = [](const Pull &pull) { return PICK::GET::picks(pull.alt); },
   .turn = ::turned,
   .drop = ::dropped,
   .asked = ::asked});

}  // namespace

auto PIXELS::VIEWS::PICK::pulling() -> const Pulling & { return ::now; }

auto PIXELS::VIEWS::PICK::worn(const Pulling &pulling) -> Colour {
  return pulling.window ? COLOUR::GET::trial() : HANDS::GET::first();
}
