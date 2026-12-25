// SPDX-License-Identifier: AGPL-3.0-or-later
#include "pick.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot PAGE = "tools";
constexpr STRING::Hot CHOSEN = "selected", REST = "place";
constexpr Whole ASKED = 10;

struct Choice {
  STRING::Hot button = "";
  Flag aimed = false;
};
constexpr Choice CHOICES[] = {{"pick.shown", false}, {"pick.aimed", true}};

void turned() {
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const Flag ours = FACE::GET::over() == page;
  for (const auto &[button, aimed] : ::CHOICES)
    if (ours && GUI::GET::clicked(page, button)) PICK::choose(aimed);
  for (const auto &[button, aimed] : ::CHOICES)
    GUI::set(
      page, button,
      GUI::Style{aimed == PICK::GET::aimed() ? ::CHOSEN : ::REST});
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "pick.options", .stage = TURN, .rank = ::ASKED, .turn = ::turned});

}  // namespace
