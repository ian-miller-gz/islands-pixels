// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "../cartridge.hpp"
#include "picture.mask.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto empty(const Rows &rows) -> Flag { return rows == Rows{}; }

void widened(Window &box, Cell at, const Rows &rows) {
  Row wide = 0;
  for (const Row row : rows) wide |= row;
  const auto stands = [](Row row) { return row != 0; };
  const Integer north = std::ranges::find_if(rows, stands) - rows.begin();
  const Integer south =
    std::find_if(rows.rbegin(), rows.rend(), stands).base() - rows.begin();
  box.from.x = std::min<Integer>(box.from.x, at.x + std::countr_zero(wide));
  box.from.y = std::min<Integer>(box.from.y, at.y + north);
  box.to.x = std::max<Integer>(box.to.x, at.x + std::bit_width(wide));
  box.to.y = std::max<Integer>(box.to.y, at.y + south);
}

}  // namespace

auto PIXELS::PICTURE::rows(const Mask &mask, Whole tile) -> Rows {
  const auto found = mask.tiles.find(tile);
  return found == mask.tiles.end() ? Rows{} : found->second;
}

void PIXELS::PICTURE::put(Mask &mask, Whole tile, const Rows &rows) {
  Rows held = inside(mask.size, tile);
  for (Whole y = 0; y < SIDE; ++y) held[y] &= rows[y];
  if (::empty(held))
    mask.tiles.erase(tile);
  else
    mask.tiles.insert_or_assign(tile, held);
}

auto PIXELS::PICTURE::chosen(const Mask &mask, Cell cell) -> Flag {
  const auto found = mask.tiles.find(seat(mask.size, cell));
  if (found == mask.tiles.end()) return false;
  return (found->second[Whole(cell.y) % SIDE] >> Whole(cell.x) % SIDE & 1) != 0;
}

auto PIXELS::PICTURE::box(const Mask &mask) -> Window {
  if (mask.tiles.empty()) return {};
  const Cell far = window(mask.size).to;
  Window box{far, {0, 0}};
  for (const auto &[tile, rows] : mask.tiles)
    ::widened(box, corner(mask.size, tile), rows);
  return box;
}

auto PIXELS::PICTURE::count(const Mask &mask) -> Whole {
  Whole count = 0;
  for (const auto &[tile, rows] : mask.tiles)
    for (const Row row : rows) count += Whole(std::popcount(row));
  return count;
}

auto PIXELS::PICTURE::drawn(const Tile &tile) -> Rows {
  Rows rows{};
  if (!tile) return rows;
  for (Whole place = 0; place < tile->size(); ++place)
    rows[place / SIDE] |= Row((*tile)[place].alpha != 0) << place % SIDE;
  return rows;
}

auto PIXELS::PICTURE::drawn(const Tiles &tiles) -> Mask {
  Mask mask{tiles.size, {}};
  for (Whole tile = 0; tile < PICTURE::tiles(tiles.size); ++tile)
    if (const Tile &held = at(tiles, tile)) put(mask, tile, drawn(held));
  return mask;
}
