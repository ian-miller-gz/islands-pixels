// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.worn.hpp"

#include <bit>
#include <utility>

namespace {
using namespace PIXELS;
using namespace PIXELS::TOOLS::WORN;
using PALETTE::Colour;

constexpr Word SPREAD = 0x9e3779b9;
constexpr Whole BITS = 32 - std::countr_zero(ROOM);

auto slot(Work &work, Word colour) -> Tally & {
  Whole at = Word(colour * ::SPREAD) >> ::BITS;
  while (work.table[at].colour != 0 && work.table[at].colour != colour)
    at = (at + 1) % ROOM;
  return work.table[at];
}

void add(Work &work, Word colour, Whole count) {
  if (count == 0 || over(work)) return;
  Tally &tally = ::slot(work, colour);
  if (tally.colour == 0) ++work.colours;
  tally.colour = colour;
  tally.count += count;
}

void counted(Work &work) {
  const PICTURE::Tile tile = std::exchange(work.held, nullptr);
  if (!tile) return;
  Word last = 0;
  Whole run = 0;
  for (Colour pixel : *tile) {
    if (pixel.alpha == 0) continue;
    pixel.alpha = PALETTE::WHOLE;
    const Word colour = std::bit_cast<Word>(pixel);
    if (colour != last) ::add(work, last, std::exchange(run, 0) * work.times);
    last = colour;
    ++run;
  }
  ::add(work, last, run * work.times);
}

auto taken(Work &work) -> const PICTURE::Tile & {
  const PICTURE::Tiles &tiles = work.layers[work.layer];
  const PICTURE::Tile &tile = PICTURE::at(tiles, work.tile++);
  if (work.tile < PICTURE::tiles(tiles.size) && tiles.table) return tile;
  work.tile = 0;
  ++work.layer;
  return tile;
}

}  // namespace

auto PIXELS::TOOLS::WORN::begin(const PICTURE::Picture &picture) -> Work {
  Work work;
  for (const PICTURE::Layer &layer : picture.layers)
    work.layers.push_back(layer.tiles);
  return work;
}

auto PIXELS::TOOLS::WORN::turn(Work &work, Whole tiles) -> Flag {
  while (work.layer < work.layers.size() && !over(work)) {
    const PICTURE::Tile &tile = ::taken(work);
    if (!tile) continue;
    if (tile == work.held) {
      ++work.times;
      continue;
    }
    ::counted(work);
    work.held = tile;
    work.times = 1;
    if (--tiles == 0) return false;
  }
  ::counted(work);
  return true;
}

auto PIXELS::TOOLS::WORN::over(const Work &work) -> Flag {
  return work.colours > PALETTE::MOST;
}
