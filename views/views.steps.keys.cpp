// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.hearing.hpp"
#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot AREA = "Program", UNDO = "Undo", REDO = "Redo";

auto undone() -> Flag {
  STEPS::undo();
  return true;
}

auto redone() -> Flag {
  STEPS::redo();
  return true;
}

auto row(STRING::Hot act, Whole code, Flag shift) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = code, .control = true, .shift = shift},
    .repeats = true};
}

const Flag filed =
  HEARING::offer(HEARING::Act{::row(::UNDO, 'Z', false), ::undone}) &&
  HEARING::offer(HEARING::Act{::row(::REDO, 'Z', true), ::redone}) &&
  HEARING::offer(HEARING::Act{::row(::REDO, 'Y', false), ::redone});

}  // namespace
