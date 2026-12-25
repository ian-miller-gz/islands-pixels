// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "palette.press.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWS::PALETTE::Place;
using VIEWS::PALETTE::route;
namespace SWATCHES = PIXELS::PALETTE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot FULL = "note.full";

void told(const DOCUMENTS::Told &told) {
  if (told.document != route().document) return;
  if (told.edit.before.palette == told.edit.after.palette) return;
  static_cast<void>(VIEWS::PALETTE::drop());
}

const Flag filed = STEPS::offer(
                     STEPS::Step{
                       .name = VIEWS::PALETTE::PAGE,
                       .rank = STEPS::PULL,
                       .escape = VIEWS::PALETTE::drop,
                       .stands = VIEWS::PALETTE::carries}) &&
                   DOCUMENTS::offer({.name = "palette.carry", .told = ::told});

void landed(Whole document, Whole swatch, Whole gap, Flag copy) {
  const SWATCHES::Palette &palette = DOCUMENTS::GET::picture(document).palette;
  if (copy && palette.swatches.size() >= SWATCHES::MOST)
    return FOOT::note(FOOT::TOLD, ::FULL);
  const Whole hands[] = {
    VIEWS::PALETTE::GET::aimed(document, VIEWS::PALETTE::FIRST),
    VIEWS::PALETTE::GET::aimed(document, VIEWS::PALETTE::SECOND)};
  if (!VIEWS::PALETTE::take(
        document, copy ? SWATCHES::lent(palette, swatch, gap)
                       : SWATCHES::moved(palette, swatch, gap)))
    return;
  for (const Place hand : {VIEWS::PALETTE::FIRST, VIEWS::PALETTE::SECOND}) {
    const Whole at = hands[hand - VIEWS::PALETTE::FIRST];
    const Whole lent = at >= gap ? at + 1 : at;
    if (at == NONE) continue;
    VIEWS::PALETTE::aim(
      document, copy ? lent : SWATCHES::followed(at, swatch, gap), hand);
  }
}

}  // namespace

void PIXELS::VIEWS::PALETTE::carry(GUI::Handle page, Flag closed) {
  const CARRY::Drop drop = CARRY::turn(
    {.document = page,
     .list = LIST,
     .line = "palette.drop",
     .flow = TOOLS::CARRY::ACROSS,
     .count = shown().swatches.size(),
     .from = route().swatch,
     .copy = route().copy,
     .closed = closed,
     .cell = CELL,
     .across = SWATCHES::ACROSS},
    route().from);
  if (!drop.landed) return;
  const Route last = std::exchange(route(), {});
  ::landed(last.document, last.swatch, drop.gap, last.copy);
}

auto PIXELS::VIEWS::PALETTE::drop() -> Flag {
  const Flag carried = carries();
  route().deaf = true;
  if (carried) CARRY::drop();
  return carried;
}

auto PIXELS::VIEWS::PALETTE::carries() -> Flag {
  return route().document != 0 && route().travelled && !route().deaf;
}

auto PIXELS::VIEWS::PALETTE::lifted() -> Whole {
  return carries() && !route().copy ? route().swatch : NONE;
}
