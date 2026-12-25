// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.cells.hpp"

#include <format>

#include <island/gui/tip.hpp>

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWS::PALETTE::Shown;
namespace SWATCHES = PIXELS::PALETTE;

constexpr GFX::Color BLACK = {0.0f, 0.0f, 0.0f, 1.0f};
constexpr GFX::Color WHITE = {1.0f, 1.0f, 1.0f, 1.0f};
constexpr Float FAINT = 0.4f;

auto said(const SWATCHES::Swatch &swatch) -> String {
  const String colour = FOOT::written(SWATCHES::colour(swatch));
  return swatch.name.empty() ? colour : swatch.name + " " + colour;
}

struct Seat {
  String cell, ink, ring, dot;
};

auto seat(Whole place) -> Seat {
  const Whole row = place / SWATCHES::ACROSS, at = place % SWATCHES::ACROSS;
  const String cell = std::format(
    "{}.{}{}{}", VIEWS::PALETTE::LIST, row, VIEWS::PALETTE::CELL, at);
  return {cell, cell + ".ink", cell + ".ring", cell + ".dot"};
}

auto dressed(const Shown &shown, Whole swatch, const Seat &seat) -> Status {
  const GUI::Handle page = shown.page;
  const SWATCHES::Swatch &one = shown.palette.swatches[swatch];
  const SWATCHES::Colour colour = SWATCHES::colour(one);
  GFX::Color ink = CELLS::coloured(colour);
  if (swatch == shown.lifted) ink.a = ::FAINT;
  const GFX::Color mark = SWATCHES::dark(colour) ? ::WHITE : ::BLACK;
  const Flag framed = swatch == shown.first, dotted = swatch == shown.second;
  GUI::TIP::note(
    page, seat.cell.c_str(), shown.carried ? String() : ::said(one));
  return GUI::set(page, seat.ink.c_str(), ink) |
         GUI::set(page, seat.ring.c_str(), GUI::Edge{mark}) |
         GUI::set(page, seat.ring.c_str(), GUI::Visibility{framed}) |
         GUI::set(page, seat.dot.c_str(), mark) |
         GUI::set(page, seat.dot.c_str(), GUI::Visibility{dotted});
}

}  // namespace

auto PIXELS::VIEWS::PALETTE::written(const Shown &shown) -> Flag {
  const Whole count = shown.palette.swatches.size();
  const Whole before = shown.top * SWATCHES::ACROSS;
  const Whole left = count > before ? count - before : 0;
  const Whole room = shown.window * SWATCHES::ACROSS;
  Status missed = 0;
  for (Whole place = 0; place < room; ++place) {
    const Flag stands = place < left;
    if (!stands && place % SWATCHES::ACROSS == 0) break;
    const Seat seat = ::seat(place);
    missed |= GUI::set(shown.page, seat.cell.c_str(), GUI::Visibility{stands});
    if (!stands) GUI::TIP::note(shown.page, seat.cell.c_str(), "");
    if (stands) missed |= ::dressed(shown, before + place, seat);
  }
  return missed == 0;
}
