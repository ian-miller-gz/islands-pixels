// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "picture.runs.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

struct Part {
  Whole tile = 0, row = 0;
  Row bits = 0;
};

template <typename Act>
void parted(Size size, const Run &run, Cell at, Act act) {
  const Integer y = at.y + run.from.y, x = at.x + run.from.x;
  if (y < 0 || Whole(y) >= size.h) return;
  const Integer end = std::min(x + Integer(run.wide), Integer(size.w));
  for (Whole from = Whole(std::max<Integer>(x, 0)); Integer(from) < end;) {
    const Whole to = std::min(Whole(end), (from / SIDE + 1) * SIDE);
    const Row bits = ~Row{0} >> (SIDE - (to - from)) << from % SIDE;
    act(
      Part{
        Whole(y) / SIDE * across(size) + from / SIDE, Whole(y) % SIDE, bits});
    from = to;
  }
}

struct Met {
  Whole tile = NONE;
  Rows *rows = nullptr;
};

auto met(Mask &mask, Met &last, Whole tile, Flag lay) -> Rows * {
  if (last.tile == tile) return last.rows;
  const auto found =
    lay ? mask.tiles.try_emplace(tile).first : mask.tiles.find(tile);
  last = {tile, found == mask.tiles.end() ? nullptr : &found->second};
  return last.rows;
}

auto turned(Rows *rows, const Part &part, Flag lay) -> Whole {
  if (rows == nullptr) return 0;
  Row &row = (*rows)[part.row];
  const Row changed = part.bits & (lay ? ~row : row);
  row ^= changed;
  return Whole(std::popcount(changed));
}

auto walked(
  Mask &mask, const Vector<Run> &runs, Cell at, Vector<Whole> &touched,
  Flag lay) -> Whole {
  Vector<Flag> named(tiles(mask.size));
  for (const Whole tile : touched)
    if (tile < named.size()) named[tile] = true;
  Whole count = 0;
  Met last;
  const auto laid = [&](const Part &part) {
    const Whole changed =
      ::turned(::met(mask, last, part.tile, lay), part, lay);
    count += changed;
    if (changed == 0 || named[part.tile]) return;
    named[part.tile] = true;
    touched.push_back(part.tile);
  };
  for (const Run &run : runs) ::parted(mask.size, run, at, laid);
  return count;
}

}  // namespace

auto PIXELS::PICTURE::put(
  Mask &mask, const Vector<Run> &runs, Cell at, Vector<Whole> &touched)
  -> Whole {
  return ::walked(mask, runs, at, touched, true);
}

auto PIXELS::PICTURE::take(
  Mask &mask, const Vector<Run> &runs, Cell at, Vector<Whole> &touched)
  -> Whole {
  const Whole count = ::walked(mask, runs, at, touched, false);
  for (const Whole tile : touched)
    if (rows(mask, tile) == Rows{}) mask.tiles.erase(tile);
  return count;
}
