// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.surface.fade.share.hpp"

#include <algorithm>

auto PIXELS::VIEWS::SURFACE::FADE::shared(const Sheet &sheet, Whole share)
  -> Share {
  const Whole count = sheet.tiles.size(), most = SHARES;
  const auto from = sheet.tiles.begin();
  Share made{
    .stamp = sheet.stamp,
    .level = sheet.level,
    .from = count * share / most,
    .pictures = {},
    .tiles =
      {from + Integer(count * share / most),
       from + Integer(count * (share + 1) / most)},
    .flat = {},
    .rows = Vector<Vector<Made>>(sheet.knots.size())};
  for (const PICTURE::Channel knot : sheet.knots)
    made.pictures.push_back(
      COMPOSITE::FADE::at(sheet.picture, sheet.layer, knot));
  return made;
}

auto PIXELS::VIEWS::SURFACE::FADE::turned(Share &share) -> Flag {
  const Whole place = share.rows.front().size();
  if (place == share.tiles.size()) return true;
  const Whole tile = share.tiles[place];
  for (Whole knot = 0; knot < share.pictures.size(); ++knot) {
    const PICTURE::Picture &picture = share.pictures[knot];
    share.rows[knot].push_back(
      SURFACE::made(
        picture.size, tile, COMPOSITE::quick(share.flat, picture, tile),
        {share.level, 1}));
  }
  return place + 1 == share.tiles.size();
}

void PIXELS::VIEWS::SURFACE::FADE::landed(Share &share) {
  for (auto &[region, sheet] : sheets()) {
    if (sheet.stamp != share.stamp) continue;
    for (Whole knot = 0; knot < share.rows.size(); ++knot)
      std::ranges::move(
        share.rows[knot], sheet.rows[knot].begin() + Integer(share.from));
    ++sheet.landed;
  }
}
