// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "views.hearing.hpp"
#include "views.selection.hpp"
#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot AREA = "Select";

template <void (*ACT)(Whole)>
auto acted() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) ACT(front);
  return front != 0;
}

auto escaped() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (!DOCUMENTS::GET::picture(front).selection) return false;
  SELECTION::none(front);
  return true;
}

auto row(STRING::Hot act, Char letter, Flag shift = false) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(letter), .control = true, .shift = shift}};
}

const Flag filed =
  HEARING::offer(Act{::row("All", 'A'), ::acted<SELECTION::all>, true}) &&
  HEARING::offer(Act{::row("None", 'D'), ::acted<SELECTION::none>, true}) &&
  HEARING::offer(
    Act{::row("Invert", 'I', true), ::acted<SELECTION::rest>, true}) &&
  STEPS::offer(
    STEPS::Step{
      .name = "selection", .rank = STEPS::SELECTION, .escape = ::escaped});

}  // namespace
