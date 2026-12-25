// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include <island/gui/gui.hpp>
#include <island/input.hpp>
#include <island/window/backend.hpp>

#include "../../views.hpp"
#include "canvas.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PRESS::Pull;

constexpr STRING::Hot NAME = "hand";
constexpr Char SPACE = ' ';
constexpr Whole WORN = 960;

struct Before {
  Whole region = 0, document = 0;
  VIEWPORT::Stand stand;
};
Before before;

auto written() -> Flag {
  return std::ranges::any_of(FACE::GET::pages(), [](const FACE::Page &page) {
    return GUI::GET::seated(FACE::GET::page(page.name));
  });
}

auto pulls() -> Flag { return std::string_view(PRESS::GET::taker()) == ::NAME; }

auto wants(const Pull &pull) -> Flag {
  if (!CANVAS::ready()) return false;
  ::before = {
    pull.region, pull.document, VIEWPORTS::GET::standing(pull.region)};
  return true;
}

void turned(const Pull &pull) {
  if (pull.from.x == pull.to.x && pull.from.y == pull.to.y) return;
  const Whole step = VIEWPORTS::GET::standing(pull.region).step;
  const auto [x, y] = VIEWPORT::middle(
    VIEWPORTS::GET::window(pull.region).from,
    VIEWPORTS::GET::screen(pull.region), step);
  VIEWPORTS::stand(
    pull.region,
    {step, {x + pull.from.x - pull.to.x, y + pull.from.y - pull.to.y}, false});
}

void dropped() {
  if (REGIONS::GET::document(::before.region) == ::before.document)
    VIEWPORTS::stand(::before.region, ::before.stand);
}

void worn() {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (
    ::pulls() ||
    (hover.over && *PRESS::GET::taker() == '\0' && CANVAS::ready()))
    GUI::wear(SPLIT::GET::page(hover.region), WINDOW::MOVE);
}

const Flag filed =
  PRESS::offer(
    {.name = ::NAME,
     .rank = PRESS::HAND,
     .wants = ::wants,
     .turn = ::turned,
     .drop = ::dropped}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::WORN, .turn = ::worn}) &&
  OUTLINE::TIP::veil([](Whole) { return CANVAS::ready(); });

}  // namespace

auto PIXELS::VIEWS::CANVAS::ready() -> Flag {
  return INPUT::GET::held(Whole(::SPACE)) && !::written();
}
