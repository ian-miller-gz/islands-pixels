// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "raised.menu.internal.hpp"

namespace {
using namespace PIXELS::VIEWS;
using MENU::Line;

constexpr STRING::Hot ROWS = "menu.rows";
constexpr Float LEAST = 176.0f, EDGE = 12.0f, AIR = 6.0f, PITCH = 26.0f;
constexpr Float SIZE = 14.0f, SMALL = 13.0f, DOWN = 5.0f, DEEP = 16.0f;
constexpr Float TICK = 20.0f, APART = 24.0f, SLACK = 1.0f;

auto marked(const Vector<Line> &lines) -> Float {
  return std::ranges::any_of(lines, &Line::ticked) ? ::TICK : 0.0f;
}

auto needed(const Line &line) -> Float {
  const Float key = ROOM::wide(line.key, ::SMALL);
  return ROOM::wide(line.text, ::SIZE) + (key > 0.0f ? ::APART + key : 0.0f);
}

void named(GUI::Handle page, const String &row, const Line &line, Float from) {
  const String name = row + ".name";
  GUI::set(page, name.c_str(), GUI::Position{::EDGE + from, ::DOWN});
  GUI::set(page, name.c_str(), GUI::Text{line.text});
  GUI::set(
    page, name.c_str(),
    line.able ? GUI::GET::style(page, "ink").color
              : GUI::GET::style(page, "idle").edge);
}

void written(
  GUI::Handle page, const String &row, const Line &line, Float from) {
  const String key = row + ".key", tick = row + ".tick", rule = row + ".rule";
  GUI::set(page, row.c_str(), GUI::Style{line.able ? "entry" : "idle"});
  ::named(page, row, line, from);
  GUI::set(
    page, key.c_str(),
    GUI::Extent{std::ceil(ROOM::wide(line.key, ::SMALL)), ::DEEP});
  GUI::set(page, key.c_str(), GUI::Text{line.key});
  GUI::set(page, tick.c_str(), GUI::Visibility{line.ticked});
  GUI::set(page, rule.c_str(), GUI::Visibility{line.begins});
}

}  // namespace

auto PIXELS::VIEWS::MENU::size(const Vector<Line> &lines) -> GUI::Extent {
  Float most = 0.0f;
  for (const Line &line : lines) most = std::max(most, ::needed(line));
  return {
    std::max(::LEAST, std::ceil(most + ::marked(lines) + 2 * ::EDGE)),
    Float(lines.size()) * ::PITCH + 2 * ::AIR};
}

void PIXELS::VIEWS::MENU::lay(const Vector<Line> &lines, const ROOM::Box &box) {
  const GUI::Handle page = FACE::GET::page(PAGE);
  GUI::set(page, ::ROWS, GUI::Extent{box.w, box.h - 2 * ::AIR + ::SLACK});
  GUI::set(page, ::ROWS, GUI::Rows{lines.size()});
  const Whole first = GUI::GET::first(page, ::ROWS);
  const Whole shown = GUI::GET::window(page, ::ROWS);
  const Float from = ::marked(lines);
  for (Whole row = 0; row < shown && first + row < lines.size(); ++row)
    ::written(
      page, std::format("{}.{}", ::ROWS, row), lines[first + row], from);
}

auto PIXELS::VIEWS::MENU::pressed() -> Whole {
  const GUI::Handle page = FACE::GET::page(PAGE);
  return GUI::GET::activated(page, ::ROWS) ? GUI::GET::cursor(page, ::ROWS)
                                           : NONE;
}
