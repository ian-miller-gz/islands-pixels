// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../views.hpp"
#include "sized.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot AREA = "Canvas", KEYED = "Canvas size", LIST = "picture";
constexpr RAISED::Control DOOR = {"pixels", "door.picture"};
constexpr Whole FIRST = 210, SECOND = 220, THIRD = 230;

auto front() -> Whole { return REGIONS::GET::document(SPLIT::GET::focus()); }

auto able() -> Flag { return PRESS::GET::shown(SPLIT::GET::focus()); }

void sized() {
  SIZED::stand(::front(), SIZED::GET::whole(::front()));
  RAISED::raise(SIZED::NAME, ::DOOR);
}

void cropped() {
  ::sized();
  SIZED::select();
}

void trimmed() {
  if (SIZED::trim(::front())) RAISED::raise(SIZED::NAME, ::DOOR);
}

auto keyed() -> Flag {
  if (std::string_view(RAISED::GET::standing()) == SIZED::NAME)
    RAISED::lower();
  else if (!STEPS::GET::standing())
    ::sized();
  return true;
}

const Flag filed = HEARING::offer(
                     HEARING::Act{
                       {.area = ::AREA,
                        .act = ::KEYED,
                        .chord = {.code = 'C'},
                        .view = PRESS::VIEW},
                       ::keyed}) &&
                   MENU::offer(
                     {.menu = ::LIST,
                      .id = "sized.size",
                      .rank = ::FIRST,
                      .act = ::sized,
                      .able = ::able,
                      .key = ::KEYED}) &&
                   MENU::offer(
                     {.menu = ::LIST,
                      .id = "sized.crop",
                      .rank = ::SECOND,
                      .act = ::cropped,
                      .able = ::able}) &&
                   MENU::offer(
                     {.menu = ::LIST,
                      .id = "sized.trim",
                      .rank = ::THIRD,
                      .act = ::trimmed,
                      .able = ::able});

}  // namespace
