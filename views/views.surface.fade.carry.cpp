// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "views.surface.fade.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using namespace PIXELS::VIEWS;
using SURFACE::Made;
using SURFACE::FADE::Sheet;

auto across(const Sheet &sheet) -> Whole {
  return Whole(std::ceil(std::sqrt(Float(sheet.knots.size()))));
}

auto box(const Sheet &sheet) -> Size {
  const Whole last = sheet.tiles.back();
  const Size inside = SURFACE::part(sheet.picture.size, last, 0);
  const Cell from = corner(sheet.picture.size, sheet.tiles.front());
  const Cell to = corner(sheet.picture.size, last);
  return COMPOSITE::halved(
    {Whole(to.x - from.x) + inside.w, Whole(to.y - from.y) + inside.h},
    sheet.level);
}

}  // namespace

auto PIXELS::VIEWS::SURFACE::FADE::extent(const Sheet &sheet) -> Size {
  const Size one = ::box(sheet);
  const Whole wide = ::across(sheet), count = sheet.knots.size();
  return {one.w * wide, one.h * ((count + wide - 1) / wide)};
}

auto PIXELS::VIEWS::SURFACE::FADE::seat(const Sheet &sheet, Whole knot)
  -> Seat {
  const Size one = ::box(sheet);
  const Whole wide = ::across(sheet);
  const Cell from = corner(sheet.picture.size, sheet.tiles.front());
  return {
    sheet.texture,
    sheet.picture.size,
    {Integer(knot % wide * one.w) - (from.x >> sheet.level),
     Integer(knot / wide * one.h) - (from.y >> sheet.level)},
    sheet.level};
}

void PIXELS::VIEWS::SURFACE::FADE::carry(Sheet &sheet) {
  if (sheet.landed < SHARES || sheet.carried == sheet.rows.size()) return;
  Vector<Made> &made = sheet.rows[sheet.carried];
  Vector<const Made *> rows;
  std::ranges::transform(
    made, std::back_inserter(rows), [](const Made &one) { return &one; });
  SURFACE::carry(seat(sheet, sheet.carried), rows);
  made = {};
  ++sheet.carried;
}

auto PIXELS::VIEWS::SURFACE::FADE::source(
  const Sheet &sheet, const Screen &screen) -> Source {
  const Channel opacity =
    PICTURE::layer(screen.laid, sheet.layer).facts.opacity;
  const auto [knot, part] = COMPOSITE::FADE::step(sheet.knots, opacity);
  return {seat(sheet, knot), seat(sheet, knot + 1).at, part};
}
