// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.patterns.hpp"

#include <algorithm>
#include <format>
#include <iterator>

#include <island/gui/tip.hpp>

#include "../text.hpp"
#include "views.face.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PATTERNS::Kind;
using PATTERNS::Row;

constexpr STRING::Hot BUTTON = "button", IMAGE = "image", INK = "ink";
constexpr STRING::Hot CHOSEN = "selected", REST = "entry";
constexpr Float SIDE = 24.0f, MARK = 16.0f, RIM = (SIDE - MARK) / 2.0f;
constexpr STRING::Hot NAMES[TOOLS::PATTERN::KINDS] = {
  "smooth", "bands", "2x2", "4x4", "8x8", "rows", "columns", "diagonals"};

struct Hung {
  GUI::Handle page = GUI::NONE;
  Whole generation = 0;
};
Map<String, Hung> pages;

auto button(const Row &row, Whole kind) -> String {
  return std::format("{}.{}", row.id, kind);
}

void hung(GUI::Handle page, const Row &row, Whole kind) {
  const Flag own = kind == TOOLS::PATTERN::BANDS;
  const String id = ::button(row, kind), mark = id + ".mark";
  const String picture = own ? row.mark : std::format("mark.pattern.{}", kind);
  const String tooltip =
    own ? row.tooltip : std::format("pattern.{}.tooltip", kind);
  GUI::NODES::create(page, row.id, ::BUTTON, id.c_str());
  GUI::set(page, id.c_str(), GUI::Extent{::SIDE, ::SIDE});
  GUI::NODES::create(page, id.c_str(), ::IMAGE, mark.c_str());
  GUI::set(page, mark.c_str(), GUI::Style{::INK});
  GUI::set(page, mark.c_str(), GUI::Position{::RIM, ::RIM});
  GUI::set(page, mark.c_str(), GUI::Extent{::MARK, ::MARK});
  GUI::set(page, mark.c_str(), GUI::Image{picture});
  GUI::TIP::note(page, id.c_str(), PIXELS::TEXT::get(tooltip));
}

void hung(GUI::Handle page, const Row &row) {
  auto &[home, generation] = ::pages[row.id];
  if (page == home && generation == GUI::GET::generation(page)) return;
  for (Whole kind = row.smooth ? 0 : 1; kind < TOOLS::PATTERN::KINDS; ++kind)
    ::hung(page, row, kind);
  home = page;
  generation = GUI::GET::generation(page);
}

}  // namespace

auto PIXELS::VIEWS::PATTERNS::turn(
  GUI::Handle page, const Row &row, Kind standing) -> Kind {
  ::hung(page, row);
  const Whole first = row.smooth ? 0 : 1;
  const Flag ours = FACE::GET::over() == page;
  for (Whole kind = first; kind < TOOLS::PATTERN::KINDS; ++kind)
    if (ours && GUI::GET::clicked(page, ::button(row, kind).c_str()))
      standing = Kind(kind);
  for (Whole kind = first; kind < TOOLS::PATTERN::KINDS; ++kind)
    GUI::set(
      page, ::button(row, kind).c_str(),
      GUI::Style{kind == Whole(standing) ? ::CHOSEN : ::REST});
  return standing;
}

auto PIXELS::VIEWS::PATTERNS::name(Kind kind) -> STRING::Hot {
  return ::NAMES[kind];
}

auto PIXELS::VIEWS::PATTERNS::named(const String &name) -> std::optional<Kind> {
  const auto *at = std::ranges::find(::NAMES, name);
  if (at == std::end(::NAMES)) return std::nullopt;
  return Kind(at - ::NAMES);
}

auto PIXELS::VIEWS::PATTERNS::half(Kind kind) -> Whole {
  return std::max<Whole>(TOOLS::PATTERN::levels(kind) / 2, 1);
}
