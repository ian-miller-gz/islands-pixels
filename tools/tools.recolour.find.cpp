// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>
#include <numeric>

#include "../cartridge.hpp"
#include "tools.recolour.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::RECOLOUR::Found;
using TOOLS::RECOLOUR::Wearer;

constexpr Word SHADE = std::bit_cast<Word>(
  Colour{PALETTE::WHOLE, PALETTE::WHOLE, PALETTE::WHOLE, 0});

auto wears(Colour pixel, Word worn) -> Flag {
  const Word bits = std::bit_cast<Word>(pixel);
  return (bits & ::SHADE) == worn && (bits & ~::SHADE) != 0;
}

auto any(const Pixels &pixels, Word worn) -> Flag {
  Word found = 0;
  for (const Colour &pixel : pixels) found |= Word(::wears(pixel, worn));
  return found != 0;
}

auto worn(const Tile &tile, Word worn) -> Wearer {
  Wearer wearer{.tile = tile};
  if (!::any(*tile, worn)) return wearer;
  const Colour *pixel = tile->data();
  for (Row &row : wearer.rows) {
    for (Whole x = 0; x < SIDE; ++x, ++pixel)
      row |= Row(::wears(*pixel, worn)) << x;
    wearer.pixels += Whole(std::popcount(row));
  }
  return wearer;
}

auto met(Found &found, const Tile &tile) -> Whole {
  const auto [at, fresh] = found.met.try_emplace(tile.get(), NONE);
  if (!fresh) return at->second;
  Wearer wearer = ::worn(tile, std::bit_cast<Word>(found.worn));
  if (wearer.pixels == 0) return NONE;
  at->second = found.wearers.size();
  found.wearers.push_back(std::move(wearer));
  return at->second;
}

void visited(Found &found) {
  const Whole place = found.layer, tile = found.tile;
  const Layer &layer = found.picture.layers[place];
  found.layer = (place + 1) % found.picture.layers.size();
  if (found.layer == 0) ++found.tile;
  const Tile &held = at(layer.tiles, tile);
  const Whole wearer = held ? ::met(found, held) : NONE;
  if (wearer == NONE) return;
  Wearer &one = found.wearers[wearer];
  if (layer.facts.locked) {
    found.count.kept += one.pixels;
    return;
  }
  one.open = true;
  found.count.open += one.pixels;
  found.seats.push_back({place, tile, wearer});
}

void ordered(Found &found) {
  found.places.resize(found.seats.size());
  std::ranges::iota(found.places, Whole{0});
  std::ranges::stable_sort(
    found.places, {}, [&](Whole seat) { return found.seats[seat].wearer; });
}

}  // namespace

auto PIXELS::TOOLS::RECOLOUR::begin(const Picture &picture, Colour worn)
  -> Found {
  worn.alpha = 0;
  return {.picture = picture, .worn = worn};
}

auto PIXELS::TOOLS::RECOLOUR::turn(Found &found, Whole tiles) -> Flag {
  const Whole most = PICTURE::tiles(found.picture.size);
  while (found.tile < most) {
    const Whole before = found.met.size();
    ::visited(found);
    if (found.met.size() != before && --tiles == 0) return false;
  }
  if (!found.met.empty()) ::ordered(found);
  found.met = {};
  return true;
}
