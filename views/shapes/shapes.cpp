// SPDX-License-Identifier: AGPL-3.0-or-later
#include "shapes.hpp"

#include <string_view>

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using ROSTER::Tool;

auto letter(STRING::Hot act, Char sign, Flag shared) -> KEYS::Row {
  return {
    .area = "Draw",
    .act = act,
    .chord = {.code = Whole(sign)},
    .shared = shared};
}

auto tip() -> ROSTER::Tip {
  const Flag line = std::string_view(SHAPES::GET::hand()) == SHAPES::LINE;
  const Whole size = line ? SHAPES::GET::choice().pen.size : 1;
  return {.size = size, .inked = size == 1};
}

void stepped(Integer steps) {
  SHAPES::Choice choice = SHAPES::GET::choice();
  Whole &size = choice.pen.size;
  if (choice.pen.filled) return;
  for (; steps > 0; --steps) size = TOOLS::BRUSH::larger(size);
  for (; steps < 0; ++steps) size = TOOLS::BRUSH::smaller(size);
  SHAPES::choose(SHAPES::GET::hand(), choice);
}

auto tool(
  STRING::Hot name, STRING::Hot button, const KEYS::Row &key, Whole rank = 0)
  -> Tool {
  return {
    .name = name,
    .button = button,
    .page = "shape.options",
    .key = key,
    .tip = ::tip,
    .picks = true,
    .step = ::stepped,
    .rank = rank};
}

const Flag filed =
  ROSTER::offer(
    ::tool(SHAPES::LINE, "tool.line", ::letter("Line", 'L', false))) &&
  ROSTER::offer(
    ::tool(
      SHAPES::RECTANGLE, "tool.rectangle", ::letter("Rectangle", 'U', true))) &&
  ROSTER::offer(
    ::tool(SHAPES::ELLIPSE, "tool.ellipse", ::letter("Ellipse", 'U', true), 1));

}  // namespace
