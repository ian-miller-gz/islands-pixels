// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../disk.hpp"
#include "../session.hpp"
#include "views.dress.internal.hpp"
#include "views.face.sheets.hpp"
#include "views.frame.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PIXELS::DRESS::Shade;
using PIXELS::DRESS::State;

constexpr STRING::Hot NAME = "dress", OWN = "own", LAUNCHER = "launcher";

State held;
Float last = 0.0f;

void wear(const State &state) {
  ::held = state;
  FACE::dress(::held.worn == PIXELS::DRESS::DARK);
}

void looked() {
  ::last = DISK::GET::clock();
  ::wear(PIXELS::DRESS::launched(::held, VIEWS::DRESS::look()));
}

void turned() {
  const Shade now =
    FACE::GET::dark() ? PIXELS::DRESS::DARK : PIXELS::DRESS::LIGHT;
  if (!VIEWS::DRESS::GET::waiting() && now != ::held.worn)
    ::held = PIXELS::DRESS::toggled(::held, now);
  const Float since = DISK::GET::clock() - ::last;
  if (!::held.own && since >= VIEWS::DRESS::PERIOD) ::looked();
}

auto owner(Whole) -> String { return ::held.own ? ::OWN : ::LAUNCHER; }

auto owned(Whole, const String &value) -> Flag {
  if (value != ::OWN) {
    ::held.own ? VIEWS::DRESS::follow()
               : ::wear(PIXELS::DRESS::followed(::held));
    return value == ::LAUNCHER;
  }
  State next = ::held;
  next.own = true;
  ::wear(PIXELS::DRESS::opened(next));
  return true;
}

auto kept(Whole) -> String { return PIXELS::DRESS::named(::held.kept); }

auto keep(Whole, const String &value) -> Flag {
  State next = ::held;
  next.kept = PIXELS::DRESS::shaded(value);
  if (next.kept == PIXELS::DRESS::UNKNOWN) return false;
  ::wear(next.own ? PIXELS::DRESS::opened(next) : next);
  return true;
}

const Flag filed =
  SESSION::VALUES::offer(
    {.key = "theme",
     .first = ::LAUNCHER,
     .whose = SESSION::VALUES::SETTING,
     .get = ::owner,
     .set = ::owned}) &&
  SESSION::VALUES::offer(
    {.key = "shade",
     .first = PIXELS::DRESS::named(PIXELS::DRESS::LIGHT),
     .whose = SESSION::VALUES::SETTING,
     .get = ::kept,
     .set = ::keep}) &&
  VIEWS::offer(Turn{.name = ::NAME, .stage = HEAD, .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::DRESS::open() {
  ::looked();
  ::wear(PIXELS::DRESS::opened(::held));
}

void PIXELS::VIEWS::DRESS::choose(Shade shade) {
  ::wear(PIXELS::DRESS::chosen(::held, shade));
}

void PIXELS::VIEWS::DRESS::follow() {
  ::looked();
  ::wear(PIXELS::DRESS::followed(::held));
}

auto PIXELS::VIEWS::DRESS::GET::state() -> State { return ::held; }

auto PIXELS::VIEWS::DRESS::GET::waiting() -> Flag {
  return FACE::GET::wanted() != FACE::GET::dark();
}
