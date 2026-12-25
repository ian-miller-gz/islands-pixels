// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot ZOOM = "zoom", ZOOMS = "zoom <step> | in | out | fit";
constexpr STRING::Hot PAN = "pan", PANS = "pan <x> <y> [<frames>]";
constexpr Char OVER = '/';
constexpr Whole PLACED = 3;

struct Going {
  Whole region = 0;
  VIEWPORT::Point by;
  Whole frames = 0;
};
Going going;

auto region(SHELL::Session &session) -> Whole {
  const Whole one = SPLIT::GET::focus();
  if (PRESS::GET::shown(one)) return one;
  COMMANDS::refused(session, "no picture");
  return NONE;
}

auto step(const String &said) -> Whole {
  const Whole over = said.find(::OVER);
  const Whole up = STRING::number<Whole>(said.substr(0, over));
  const Whole down =
    over == String::npos ? 1 : STRING::number<Whole>(said.substr(over + 1));
  return VIEWPORT::placed({up, down});
}

template <Integer TURNS>
void turned(SHELL::Session &session) {
  const Whole one = ::region(session);
  if (one == NONE) return;
  VIEWPORTS::zoom(
    one, VIEWPORT::stepped(VIEWPORTS::GET::standing(one).step, TURNS));
}

void fitted(SHELL::Session &session) {
  if (const Whole one = ::region(session); one != NONE)
    VIEWPORTS::stand(one, {});
}

void zoomed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole wanted = said.size() == 2 ? ::step(said[1]) : NONE;
  if (wanted == NONE) return COMMANDS::refused(session, ::ZOOMS);
  if (const Whole one = ::region(session); one != NONE)
    VIEWPORTS::zoom(one, wanted);
}

void panned(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < ::PLACED) return COMMANDS::refused(session, ::PANS);
  const Whole one = ::region(session);
  if (one == NONE) return;
  ::going = {
    one,
    {STRING::number<Float>(said[1]), STRING::number<Float>(said[2])},
    said.size() > ::PLACED ? STRING::number<Whole>(said[::PLACED]) : 1};
}

void gone() {
  if (::going.frames == 0) return;
  --::going.frames;
  VIEWPORTS::pan(::going.region, ::going.by);
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::PAN, .stage = TURN, .turn = ::gone}) &&
  COMMANDS::offer({::ZOOM, "", ::ZOOMS, ::zoomed}) &&
  COMMANDS::offer({::ZOOM, "in", ::ZOOMS, ::turned<1>}) &&
  COMMANDS::offer({::ZOOM, "out", ::ZOOMS, ::turned<-1>}) &&
  COMMANDS::offer({::ZOOM, "fit", ::ZOOMS, ::fitted}) &&
  COMMANDS::offer({::PAN, "", ::PANS, ::panned});

}  // namespace
