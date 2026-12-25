// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PRESS::Pull;

constexpr KEYS::Row KEY = {
  .area = "Draw", .act = "Fill", .chord = {.code = Whole('G')}, .shared = true};

auto wants(const Pull &pull) -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == FILL::NAME &&
         !pull.alt && !FILL::GET::working(pull.document);
}

void turned(const Pull &pull) {
  FILL::Choice choice = FILL::GET::choice();
  choice.every = choice.every || pull.shift;
  FILL::press(pull.document, VIEWPORT::cell(pull.from), choice);
  static_cast<void>(PRESS::drop());
}

const Flag filed =
  ROSTER::offer(
    ROSTER::Tool{
      .name = FILL::NAME,
      .button = "tool.fill",
      .page = "fill.options",
      .key = ::KEY,
      .tip = [] { return ROSTER::Tip{.size = 1, .inked = true}; },
      .picks = true}) &&
  PRESS::offer(
    {.name = FILL::NAME,
     .rank = PRESS::TOOL,
     .wants = ::wants,
     .turn = ::turned});

}  // namespace
