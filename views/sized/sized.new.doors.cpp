// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"
#include "sized.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot AREA = "File", ACT = "New";
constexpr RAISED::Control DOOR = {"pixels", "door.file"};
constexpr Whole FIRST = 10;

void raised() { RAISED::raise(SIZED::NEW, ::DOOR); }

const Flag filed =
  MENU::offer(
    {.menu = "file",
     .id = "new.row",
     .rank = ::FIRST,
     .act = ::raised,
     .key = ::ACT}) &&
  HEARING::offer(
    HEARING::Act{
      {.area = ::AREA, .act = ::ACT, .chord = {.code = 'N', .control = true}},
      [] {
        ::raised();
        return true;
      },
      true});

}  // namespace
