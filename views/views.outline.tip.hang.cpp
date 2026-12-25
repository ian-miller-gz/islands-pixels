// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <cmath>
#include <format>

#include "split/split.hpp"
#include "views.outline.tip.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot HOME = "outline", INK = "outline.ink", KIND = "panel";
constexpr STRING::Hot DARK = "outline.dark", LIGHT = "outline.light";
constexpr Float NARROW = VIEWPORT::TIP::NARROW;

struct Line {
  Whole hung = 0, shown = 0;
};

struct Hung {
  Line dark, light;
};
std::array<Hung, SPLIT::REGIONS> pages;

void sat(
  GUI::Handle page, STRING::Hot id, const VIEWPORT::Window &part, Float scale) {
  const auto &[from, to] = part;
  GUI::set(page, id, GUI::Position{from.x / scale, from.y / scale});
  GUI::set(
    page, id, GUI::Extent{(to.x - from.x) / scale, (to.y - from.y) / scale});
}

void lined(
  GUI::Handle page, STRING::Hot style, Line &line,
  const Vector<VIEWPORT::Window> &parts, Float scale) {
  for (Whole number = 0; number < std::max(parts.size(), line.shown);
       ++number) {
    const String id = std::format("{}.{}", style, number);
    if (number == line.hung) {
      GUI::NODES::create(page, ::HOME, ::KIND, id.c_str());
      GUI::set(page, id.c_str(), GUI::Style{style});
      ++line.hung;
    }
    const Flag stands = number < parts.size();
    GUI::set(page, id.c_str(), GUI::Visibility{stands});
    if (stands) ::sat(page, id.c_str(), parts[number], scale);
  }
  line.shown = parts.size();
}

void inked(GUI::Handle page, const ROSTER::Tip &tip, Float scale) {
  GUI::set(page, ::INK, GUI::Visibility{tip.inked});
  if (!tip.inked) return;
  const Float side = std::max(std::round(scale), 1.0f);
  const Float rim = side < ::NARROW ? 0.0f : 1.0f;
  ::sat(page, ::INK, {{rim, rim}, {side - rim, side - rim}}, scale);
}

}  // namespace

void PIXELS::VIEWS::OUTLINE::TIP::hang(Whole region, Drawn &drawn, Flag anew) {
  const GUI::Handle page = SPLIT::GET::page(region);
  Hung &hung = ::pages[region];
  if (anew) hung = {};
  const Float scale = VIEWPORT::scale(drawn.step);
  const auto &[size, round, ink] = drawn.tip;
  const VIEWPORT::TIP::Edge edge = VIEWPORT::TIP::edge({size, round}, scale);
  ::lined(page, ::DARK, hung.dark, edge.dark, scale);
  ::lined(page, ::LIGHT, hung.light, edge.light, scale);
  ::inked(page, drawn.tip, scale);
  drawn.dark = edge.dark.size();
  drawn.light = edge.light.size();
}

void PIXELS::VIEWS::OUTLINE::TIP::move(GUI::Handle page, const Drawn &drawn) {
  const Float scale = VIEWPORT::scale(drawn.step);
  const auto rounded = [scale](Integer at) {
    return std::round(Float(at) * scale) / scale;
  };
  GUI::set(
    page, ::HOME, GUI::Position{rounded(drawn.at.x), rounded(drawn.at.y)});
}
