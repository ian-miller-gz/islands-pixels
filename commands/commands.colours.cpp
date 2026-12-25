// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.colours.hpp"

#include <algorithm>
#include <bit>
#include <unordered_set>

namespace {
using namespace PIXELS;
using Set = std::unordered_set<Word>;

void counted(const PICTURE::Tile &tile, Set &found) {
  PICTURE::Colour before;
  for (const PICTURE::Colour colour : *tile) {
    if (colour == before) continue;
    before = colour;
    if (colour.alpha != 0) found.insert(std::bit_cast<Word>(colour));
  }
}

}  // namespace

auto PIXELS::COMMANDS::colours(const PICTURE::Picture &picture) -> Whole {
  const auto &table = PICTURE::layer(picture, picture.aimed).tiles.table;
  Set found;
  if (!table) return 0;
  for (const PICTURE::Tile &tile : *table)
    if (tile) ::counted(tile, found);
  return found.size();
}
