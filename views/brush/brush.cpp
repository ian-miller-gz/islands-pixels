// SPDX-License-Identifier: AGPL-3.0-or-later
#include "brush.hpp"

#include <string_view>

#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using ROSTER::Tool;

constexpr STRING::Hot AREA = "Draw", OPTIONS = "brush.options";

auto letter(STRING::Hot act, Char sign) -> KEYS::Row {
  return {
    .area = ::AREA, .act = act, .chord = {.code = Whole(sign)}, .shared = true};
}

auto tip() -> ROSTER::Tip {
  const auto &[size, round] = BRUSH::GET::choice().tip;
  const Flag lays = std::string_view(BRUSH::GET::hand()) != BRUSH::ERASER;
  return {size, round, lays && size == 1};
}

void stepped(Integer steps) {
  BRUSH::Choice choice = BRUSH::GET::choice();
  for (; steps > 0; --steps)
    choice.tip.size = TOOLS::BRUSH::larger(choice.tip.size);
  for (; steps < 0; ++steps)
    choice.tip.size = TOOLS::BRUSH::smaller(choice.tip.size);
  BRUSH::choose(BRUSH::GET::hand(), choice);
}

auto tool(STRING::Hot name, STRING::Hot button, const KEYS::Row &key) -> Tool {
  return {
    .name = name,
    .button = button,
    .page = ::OPTIONS,
    .key = key,
    .tip = ::tip,
    .picks = true,
    .step = ::stepped};
}

const Flag filed =
  ROSTER::offer(
    ::tool(BRUSH::PENCIL, "tool.pencil", ::letter("Pencil", 'B'))) &&
  ROSTER::offer(::tool(BRUSH::WIDE, "tool.brush", ::letter("Brush", 'B'))) &&
  ROSTER::offer(::tool(BRUSH::ERASER, "tool.eraser", ::letter("Eraser", 'E')));

}  // namespace
