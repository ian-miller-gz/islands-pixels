// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recover.hpp"

#include <string_view>

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr Whole SHOWN = 150;

void opened() { RECOVER::size(RAISED::GET::page()); }

void pressed() {
  const GUI::Handle page = RAISED::GET::page();
  if (RECOVER::GET::mode() == RECOVER::OFFER)
    RECOVER::answered(page);
  else
    RECOVER::chosen(page);
}

auto window(RECOVER::Mode mode) -> RAISED::Window {
  const STRING::Hot call =
    mode == RECOVER::OFFER ? RECOVER::TAKE : RECOVER::OPEN;
  return {
    .name = RECOVER::NAME,
    .panel = "recover.window",
    .title = "recover.title",
    .first = call,
    .call = call,
    .opened = ::opened,
    .turn = ::pressed,
    .under = RECOVER::lay};
}

void turned() {
  static Flag begun = false;
  if (!std::exchange(begun, true)) SESSION::RECOVER::look();
  RECOVER::offer();
  if (RECOVER::GET::mode() == RECOVER::AWAY) return;
  const GUI::Handle page = RAISED::GET::page();
  RECOVER::size(page);
  RECOVER::rows(page);
  RECOVER::draw(page);
}

const Flag filed =
  RAISED::offer(::window(RECOVER::LIST)) &&
  VIEWS::offer(
    Turn{
      .name = RECOVER::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::turned});

}  // namespace

auto PIXELS::VIEWS::RECOVER::standing() -> Standing & {
  static Standing standing;
  return standing;
}

void PIXELS::VIEWS::RECOVER::raise(
  const Standing &wanted, const RAISED::Control &at) {
  standing() = wanted;
  RAISED::offer(::window(wanted.mode));
  size(FACE::GET::page(NAME));
  RAISED::raise(NAME, at);
}

auto PIXELS::VIEWS::RECOVER::GET::mode() -> Mode {
  const Flag stands = std::string_view(RAISED::GET::standing()) == NAME;
  return stands ? standing().mode : AWAY;
}
