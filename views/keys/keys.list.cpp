// SPDX-License-Identifier: AGPL-3.0-or-later
#include "keys.hpp"

#include <algorithm>
#include <ranges>

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PIXELS::KEYS::Row;

constexpr STRING::Hot LIST = "keys.rows";
constexpr Whole REST = 1;

Whole top = 0;

auto lines() -> Vector<Vector<Row>> {
  Vector<Vector<Row>> acts;
  for (const auto &rows :
       HEARING::GET::listed() | std::views::chunk_by(PIXELS::KEYS::alike))
    acts.emplace_back(rows.begin(), rows.end());
  return acts;
}

auto room(GUI::Handle page) -> Whole {
  return Whole(
    GUI::GET::extent(page, ::LIST).h / GUI::GET::pitch(page, ::LIST));
}

auto pressed(GUI::Handle page) -> Flag {
  return std::ranges::any_of(GUI::GET::events(page), [](const auto &event) {
    return event.kind == GUI::Event::CLICKED &&
           String(event.id).starts_with(::LIST);
  });
}

void scrolled(GUI::Handle page, Whole count) {
  const Whole deep = ::room(page), last = count > deep ? count - deep : 0;
  const Whole cursor = GUI::GET::cursor(page, ::LIST), rest = ::top + ::REST;
  if (cursor == rest)
    ::top = std::min(GUI::GET::first(page, ::LIST), last);
  else if (!::pressed(page))
    ::top = std::min(::top + cursor - std::min(rest, ::top + cursor), last);
  GUI::set(page, ::LIST, GUI::Cursor{::top + ::REST});
  GUI::set(page, ::LIST, GUI::Scroll{::top});
}

void written(GUI::Handle page, Whole place, const Vector<Row> &keys) {
  const Row &row = keys.front();
  const Flag idle = VIEWS::KEYS::silenced() && PIXELS::KEYS::plain(row.chord);
  const std::pair<STRING::Hot, String> cells[] = {
    {".area", PIXELS::TEXT::get(PIXELS::KEYS::id({.area = row.area}))},
    {".act", PIXELS::TEXT::get(PIXELS::KEYS::id(row))},
    {".keys", HEARING::spelled(row.area, row.act)}};
  const GFX::Color ink = idle ? GUI::GET::style(page, "idle").edge
                              : GUI::GET::style(page, "ink").color;
  for (const auto &[cell, text] : cells) {
    const String id = String(::LIST) + "." + std::to_string(place) + cell;
    GUI::set(page, id.c_str(), GUI::Text{text});
    GUI::set(page, id.c_str(), ink);
  }
}

}  // namespace

void PIXELS::VIEWS::KEYS::stand(GUI::Handle page) {
  GUI::set(page, ::LIST, GUI::Rows{::lines().size()});
  GUI::set(page, ::LIST, GUI::Cursor{::top + ::REST});
  GUI::set(page, ::LIST, GUI::Scroll{::top});
}

void PIXELS::VIEWS::KEYS::list(GUI::Handle page) {
  const Vector<Vector<Row>> lines = ::lines();
  ::scrolled(page, lines.size());
  const Whole shown = std::min(::room(page), lines.size() - ::top);
  for (Whole place = 0; place < shown; ++place)
    ::written(page, place, lines[::top + place]);
}
