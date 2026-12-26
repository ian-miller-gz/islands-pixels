// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../composite.hpp"
#include "session.export.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::EXPORT;
using PICTURE::Colour;
using PICTURE::SIDE;
namespace PNG = PIXELS::EXPORT::PNG;

auto foreign(const Making &making) -> Flag {
  DISK::Stand found;
  if (making.replace || DISK::stand(making.own, found) != DISK::DONE)
    return false;
  const auto at = std::ranges::find(making.wrote, making.own, &Wrote::own);
  return at == making.wrote.end() || at->stand.size != found.size ||
         at->stand.time != found.time;
}

auto begun(Making &making) -> Flag {
  making.begun = true;
  if (::foreign(making)) return making.answer = FILING::STANDS, true;
  making.beside = FILING::beside(making.own);
  making.answer = FILING::answered(making.beside.answer);
  return making.answer != FILING::DONE;
}

auto shown(Making &making, Whole y) -> Vector<Colour> {
  const PICTURE::Size size = making.picture.size;
  const Whole across = (size.w + SIDE - 1) / SIDE;
  if (y % SIDE == 0) {
    making.tiles.clear();
    for (Whole x = 0; x < across; ++x)
      making.tiles.push_back(
        COMPOSITE::tile(making.picture, y / SIDE * across + x));
  }
  Vector<Colour> row(size.w);
  for (Whole x = 0; x < size.w; ++x)
    if (const PICTURE::Tile &tile = making.tiles[x / SIDE])
      row[x] = (*tile)[y % SIDE * SIDE + x % SIDE];
  return row;
}

void counted(Making &making) {
  Flag few = true;
  const Whole end = std::min(making.row + SIDE, making.picture.size.h);
  while (few && making.row < end)
    few =
      PIXELS::EXPORT::counted(making.colours, ::shown(making, making.row++));
  making.counted = !few || making.row == making.picture.size.h;
  if (!making.counted) return;
  if (!few) making.colours.clear();
  making.row = 0;
  making.work =
    PNG::begin({making.picture.size, making.last.scale, making.colours});
}

auto ended(Making &making) -> Flag {
  DISK::Answer answer = DISK::done(making.beside, true);
  if (answer == DISK::DONE) answer = DISK::stand(making.own, making.stand);
  making.answer = FILING::answered(answer);
  return true;
}

auto left(Making &making, FILING::Answer answer) -> Flag {
  DISK::drop(making.beside);
  making.answer = answer;
  return true;
}

}  // namespace

auto PIXELS::SESSION::EXPORT::turn(Making &making) -> Flag {
  if (making.halted) return ::left(making, FILING::HALTED);
  if (!making.begun) return ::begun(making);
  if (!making.counted) return ::counted(making), false;
  const Whole rows = making.picture.size.h;
  PNG::row(making.work, ::shown(making, making.row++));
  if (making.row == rows) PNG::end(making.work);
  making.done = Float(making.row) / Float(rows);
  const DISK::Answer added = DISK::add(making.beside, PNG::ready(making.work));
  if (added != DISK::DONE) return ::left(making, FILING::answered(added));
  return making.row == rows && ::ended(making);
}
