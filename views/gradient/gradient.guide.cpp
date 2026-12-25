// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <cmath>
#include <cstdlib>

#include <island/graphics/text/text.hpp>

#include "../../text.hpp"
#include "gradient.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWPORT::Point;

constexpr STRING::Hot DARK = "guide.dark", LIGHT = "guide.light";
constexpr STRING::Hot FROM = "guide.from", TO = "guide.to";
constexpr STRING::Hot SIZE = "canvas.size";
constexpr Float MIDDLE = 0.5f, MARK = 7.0f;
constexpr Whole SEATED = 955;

std::array<GRADIENT::Guide, SPLIT::REGIONS> guides;

struct Line {
  Point from, to;
};

auto middle(PICTURE::Cell cell) -> Point {
  return {Float(cell.x) + ::MIDDLE, Float(cell.y) + ::MIDDLE};
}

void drawn(
  GUI::Handle page, STRING::Hot id, const Line &line, Float side, Float scale) {
  const Float w = line.to.x - line.from.x, h = line.to.y - line.from.y;
  const Float length = std::hypot(w, h);
  GUI::set(page, id, GUI::Visibility{length > 0.0f});
  if (length == 0.0f) return;
  const Float off = side * ::MIDDLE / (length * scale);
  GUI::set(
    page, id, GUI::Position{line.from.x - off * h, line.from.y + off * w});
  GUI::set(page, id, GUI::Ends{{w, h}});
  GUI::set(page, id, GUI::Border{1.0f / scale});
}

void marked(GUI::Handle page, STRING::Hot id, Point at, Float scale) {
  const Float half = ::MARK * ::MIDDLE * GFX::TEXT::GET::scale() / scale;
  OUTLINE::seat(
    page, id, {{at.x - half, at.y - half}, {at.x + half, at.y + half}}, scale);
}

void hidden(Whole region) {
  const GUI::Handle page = SPLIT::GET::page(region);
  ::guides[region] = {};
  for (const STRING::Hot id : {::DARK, ::LIGHT, ::FROM, ::TO})
    OUTLINE::hide(page, id);
}

void seated(Whole region) {
  const GUI::Handle page = SPLIT::GET::page(region);
  const GRADIENT::Act &now = GRADIENT::act();
  const Flag ours = now.document != 0 && !now.released &&
                    REGIONS::GET::document(region) == now.document;
  if (!ours || !PRESS::GET::shown(region)) return ::hidden(region);
  const Line line = {::middle(now.ends.from), ::middle(now.ends.to)};
  ::guides[region] = {true, now.ends};
  const Float scale = VIEWPORT::scale(VIEWPORTS::GET::standing(region).step);
  ::drawn(page, ::DARK, line, 1.0f, scale);
  ::drawn(page, ::LIGHT, line, -1.0f, scale);
  ::marked(page, ::FROM, line.from, scale);
  ::marked(page, ::TO, line.to, scale);
}

auto side(Integer from, Integer to) -> String {
  return std::to_string(std::abs(to - from) + 1);
}

void turned() {
  const GRADIENT::Act &now = GRADIENT::act();
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) ::seated(region);
  if (now.document == 0 || now.released) return;
  const auto &[from, to] = now.ends;
  FOOT::say(
    FOOT::SIZE,
    PIXELS::TEXT::fill(::SIZE, {::side(from.x, to.x), ::side(from.y, to.y)}));
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "gradient.guide",
    .stage = TURN,
    .rank = ::SEATED,
    .turn = ::turned});

}  // namespace

auto PIXELS::VIEWS::GRADIENT::GET::guide(Whole region) -> const Guide & {
  return ::guides[region];
}
