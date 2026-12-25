// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "move.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Act;
namespace NATIVE = INPUT::KEYS;
namespace MOVING = TOOLS::MOVE;

constexpr STRING::Hot NEAR = "Nudge", FAR = "Nudge by a cell";
constexpr STRING::Hot ACROSS = "Flip across", DOWN = "Flip down";

template <Integer X, Integer Y>
auto near() -> Flag {
  return MOVE::nudge({X, Y});
}

template <Integer X, Integer Y>
auto far() -> Flag {
  const PICTURE::Lattice cell =
    GRID::GET::lattice(SESSION::DOCUMENTS::GET::front());
  return MOVE::nudge({X * Integer(cell.w), Y * Integer(cell.h)});
}

template <MOVING::Turn TURN>
auto flipped() -> Flag {
  MOVE::turn(TURN);
  return true;
}

auto arrow(NATIVE::Action key, Flag shift) -> KEYS::Row {
  return {
    .area = MOVE::AREA,
    .act = shift ? ::FAR : ::NEAR,
    .chord = {.action = key, .shift = shift},
    .repeats = true};
}

template <Integer X, Integer Y>
auto offered(NATIVE::Action key) -> Flag {
  return HEARING::offer(Act{::arrow(key, false), ::near<X, Y>}) &&
         HEARING::offer(Act{::arrow(key, true), ::far<X, Y>});
}

auto flip(STRING::Hot act, Flag shift) -> KEYS::Row {
  return {
    .area = MOVE::AREA,
    .act = act,
    .chord = {.code = Whole('H'), .control = true, .shift = shift}};
}

const Flag filed =
  ::offered<-1, 0>(NATIVE::LEFT) && ::offered<1, 0>(NATIVE::RIGHT) &&
  ::offered<0, -1>(NATIVE::UP) && ::offered<0, 1>(NATIVE::DOWN) &&
  HEARING::offer(
    Act{::flip(::ACROSS, false), ::flipped<MOVING::ACROSS>, true}) &&
  HEARING::offer(Act{::flip(::DOWN, true), ::flipped<MOVING::DOWN>, true});

}  // namespace
