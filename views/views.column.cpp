// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "../session.hpp"
#include "views.column.hpp"
#include "views.face.hpp"
#include "views.frame.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::VALUES::Row;

constexpr STRING::Hot BASE = "pixels", KEY = "column";
constexpr STRING::Hot GROUND = "layers.ground";
constexpr Float WIDE = 224.0f, DOORS = 36.0f, THICK = 8.0f;
constexpr Float FIRST = 216.0f, MOST = 4096.0f;
constexpr Float LAYERS = 148.0f, LEAST = 160.0f;

Float wanted = FIRST;

auto top() -> Float { return ROOM::GET::top() + ::DOORS; }

auto foot() -> Float { return ROOM::GET::window().h - ROOM::AIR; }

auto bar() -> Float { return ::foot() - COLUMN::GET::depth() - ::THICK; }

void grounded(GUI::Handle page) {
  const ROOM::Box box = COLUMN::GET::layers();
  GUI::set(page, ::GROUND, GUI::Position{box.x, box.y});
  GUI::set(page, ::GROUND, GUI::Extent{box.w, box.h});
}

void turned() {
  const GUI::Handle page = FACE::GET::page(::BASE);
  const Flag pulled = COLUMN::pulled(page);
  GUI::Position at = GUI::GET::position(page, COLUMN::BAR);
  if (pulled && at.y != ::bar()) {
    ::wanted = ::foot() - at.y - ::THICK;
    ::wanted = std::round(COLUMN::GET::depth());
  }
  GUI::set(page, COLUMN::BAR, GUI::Style{pulled ? "accent" : "divider"});
  ::grounded(page);
  if (at.y == ::bar()) return;
  at.y = ::bar();
  GUI::set(page, COLUMN::BAR, at);
}

auto got(Whole) -> String { return std::format("{}", ::wanted); }

auto set(Whole, const String &value) -> Flag {
  const auto depth = SESSION::VALUES::held(value, ::LEAST, ::MOST);
  ::wanted = depth.value_or(::wanted);
  return depth.has_value();
}

auto lower() -> GFX::Viewport { return ROOM::placed(COLUMN::GET::palette()); }

const Flag filed =
  VIEWS::offer(Turn{.name = ::KEY, .stage = TURN, .turn = ::turned}) &&
  SESSION::VALUES::offer(
    Row{
      .key = ::KEY,
      .first = std::format("{}", ::FIRST),
      .get = ::got,
      .set = ::set}) &&
  FACE::offer(
    FACE::Page{
      .name = "palette",
      .layout = "palette",
      .rank = FACE::PALETTE,
      .place = ::lower,
      .panel = "palette.panel"});

}  // namespace

auto PIXELS::VIEWS::COLUMN::GET::depth() -> Float {
  const Float most = ::foot() - ::top() - ::THICK - ::LAYERS;
  return std::clamp(::wanted, ::LEAST, std::max(most, ::LEAST));
}

auto PIXELS::VIEWS::COLUMN::GET::layers() -> ROOM::Box {
  return {ROOM::AIR, ::top(), ::WIDE, std::max(::bar() - ::top(), 0.0f)};
}

auto PIXELS::VIEWS::COLUMN::GET::palette() -> ROOM::Box {
  return {ROOM::AIR, ::bar() + ::THICK, ::WIDE, depth()};
}
