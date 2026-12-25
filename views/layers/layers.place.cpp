// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LAYERS::Cell;

constexpr Char DOT = '.';
constexpr Float WEST = 46.0f, EAST = 84.0f;

struct Leaf {
  STRING::Hot name = "";
  Cell cell = LAYERS::NOWHERE;
};
constexpr Leaf LEAVES[] = {
  {"eye", LAYERS::EYE}, {"lock", LAYERS::LOCK}, {"cross", LAYERS::CROSS}};

auto leaf(const String &name) -> Cell {
  for (const auto &[known, cell] : ::LEAVES)
    if (name == known) return cell;
  return LAYERS::NOWHERE;
}

auto bare(GUI::Handle page) -> Cell {
  const Float x =
    GUI::GET::spot(page).x - GUI::GET::origin(page, LAYERS::LIST).x;
  return x >= ::WEST && x < ::EAST ? LAYERS::THUMB : LAYERS::TITLE;
}

}  // namespace

auto PIXELS::VIEWS::LAYERS::part(GUI::Handle page, const String &id) -> Part {
  const String head = String(LIST) + ::DOT;
  if (!id.starts_with(head)) return {};
  const String rest = id.substr(head.size());
  const Whole dot = rest.find(::DOT);
  const Whole place = STRING::number<Whole>(rest.substr(0, dot), NONE);
  if (dot == String::npos) return {place, ::bare(page)};
  return {place, ::leaf(rest.substr(dot + 1))};
}

auto PIXELS::VIEWS::LAYERS::pressed(GUI::Handle page, const String &id)
  -> Press {
  const auto [place, cell] = part(page, id);
  if (place == NONE) return {};
  const GUI::Position at = GUI::GET::spot(page);
  const INPUT::Chord chord = GUI::GET::chorded(page);
  return {
    .document = SESSION::DOCUMENTS::GET::front(),
    .layer =
      PICTURE::STACK::layer(shown(), GUI::GET::first(page, LIST) + place),
    .cell = cell,
    .from = at,
    .at = at,
    .opened = true,
    .control = chord.control,
    .shift = chord.shift,
    .alt = chord.alt};
}

auto PIXELS::VIEWS::LAYERS::GET::seat(Whole place) -> String {
  return std::format("{}{}{}", LIST, ::DOT, place);
}

auto PIXELS::VIEWS::LAYERS::GET::row(Float y) -> Whole {
  const GUI::Handle page = GET::page();
  const Whole first = GUI::GET::first(page, LIST);
  const Whole last =
    std::min(first + GUI::GET::window(page, LIST), GUI::GET::rows(page, LIST));
  if (last <= first) return first;
  const Float step = GUI::GET::pitch(page, LIST) + GUI::GET::pad(page, LIST);
  const Float down = (y - GUI::GET::origin(page, LIST).y) / step;
  const Float most = Float(last - first - 1);
  return first + Whole(std::clamp(std::floor(down), 0.0f, most));
}
