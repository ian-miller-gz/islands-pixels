// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PRESS::Pull;

constexpr KEYS::Row KEY = {
  .area = "Select", .act = "Magic wand", .chord = {.code = Whole('W')}};

auto handed() -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == WAND::NAME;
}

auto wants(const Pull &) -> Flag { return ::handed(); }

auto waits(const Pull &pull) -> Flag {
  return ::handed() && WAND::GET::working(pull.document);
}

void pressed(const Pull &pull) {
  WAND::press(pull.document, VIEWPORT::cell(pull.from), SELECTION::join(pull));
}

void turned(const Pull &pull) {
  ::pressed(pull);
  static_cast<void>(PRESS::drop());
}

const Flag filed =
  ROSTER::offer(
    ROSTER::Tool{
      .name = WAND::NAME,
      .button = "tool.wand",
      .page = "wand.options",
      .key = ::KEY,
      .tip = [] { return ROSTER::Tip{.size = 1}; }}) &&
  SELECTION::offer({.tool = WAND::NAME, .still = ::pressed}) &&
  PRESS::offer(
    {.name = WAND::NAME,
     .rank = PRESS::TOOL,
     .wants = ::wants,
     .turn = ::turned}) &&
  PRESS::offer(
    {.name = "wand.waits",
     .rank = PRESS::FRAME,
     .wants = ::waits,
     .turn = [](const Pull &) { static_cast<void>(PRESS::drop()); }});

}  // namespace
