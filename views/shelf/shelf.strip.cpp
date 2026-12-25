// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include <island/gui/tip.hpp>

#include "shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr Float SIZE = 13.0f, NAMED = 226.0f;
constexpr STRING::Hot ABLE = "ink", IDLE = "muted";

auto coloured(
  GUI::Handle page, const String &row,
  const Vector<PIXELS::PALETTE::Colour> &colours) -> Status {
  const auto edge = [&colours](Whole at) {
    return std::round(SHELF::WIDE * Float(at) / Float(colours.size()));
  };
  Status missed = 0;
  for (Whole at = 0; at < SHELF::ACROSS; ++at) {
    const String name = row + ".strip." + std::to_string(at);
    const STRING::Hot id = name.c_str();
    const Flag stands = at < colours.size();
    missed |= GUI::set(page, id, GUI::Visibility{stands});
    if (!stands) continue;
    GUI::Extent size = GUI::GET::extent(page, id);
    size.w = edge(at + 1) - edge(at);
    missed |= GUI::set(page, id, GUI::Position{edge(at), 0.0f});
    missed |= GUI::set(page, id, size);
    missed |= GUI::set(page, id, CELLS::coloured(colours[at]));
  }
  return missed;
}

}  // namespace

auto PIXELS::VIEWS::SHELF::written(
  GUI::Handle page, const String &row, const Strip &strip) -> Flag {
  const auto part = [&row](STRING::Hot name) { return row + name; };
  const String shown = ROOM::cut(strip.name, ::SIZE, ::NAMED);
  const Flag headed = !strip.head.empty();
  GUI::TIP::note(page, row.c_str(), shown == strip.name ? "" : strip.name);
  Status missed = ::coloured(page, row, strip.colours);
  const auto lay = [&](STRING::Hot name, const auto &value) {
    missed |= GUI::set(page, part(name).c_str(), value);
  };
  lay(".head", GUI::Text{strip.head});
  lay(".head", GUI::Visibility{headed});
  lay(".name", GUI::Text{shown});
  lay(".name", GUI::Style{strip.idle ? ::IDLE : ::ABLE});
  lay(".count", GUI::Text{headed ? String() : std::to_string(strip.count)});
  lay(".aimed", GUI::Visibility{strip.marked});
  return missed == 0;
}
