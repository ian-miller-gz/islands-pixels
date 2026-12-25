// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "convert.colours.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT::COLOURS;
using PALETTE::Channel;
using PALETTE::Colour;

constexpr Whole ROOM = 2 * FEW;
constexpr Word SPREAD = 0x9e3779b9;
constexpr Whole BITS = 32 - std::countr_zero(ROOM);
constexpr Whole RED = 16, GREEN = 8;
constexpr Word ANY = Word{1} << 24;

auto slot(Vector<Tally> &table, Word colour) -> Tally & {
  Whole at = Word(colour * ::SPREAD) >> ::BITS;
  while (table[at].colour != 0 && table[at].colour != colour)
    at = (at + 1) % ::ROOM;
  return table[at];
}

}  // namespace

auto PIXELS::CONVERT::COLOURS::packed(Colour colour) -> Word {
  return ::ANY | Word(colour.red) << ::RED | Word(colour.green) << ::GREEN |
         Word(colour.blue);
}

auto PIXELS::CONVERT::COLOURS::unpacked(Word colour) -> Colour {
  return {
    Channel(colour >> ::RED), Channel(colour >> ::GREEN), Channel(colour),
    PALETTE::WHOLE};
}

void PIXELS::CONVERT::COLOURS::add(
  Colours &colours, Colour colour, Whole count) {
  if (colour.alpha == 0 || count == 0) return;
  if (!colours.cells.empty()) return gather(colours, colour, count);
  if (colours.table.empty()) colours.table.resize(::ROOM);
  Tally &tally = ::slot(colours.table, packed(colour));
  tally.count += count;
  if (tally.colour != 0) return;
  tally.colour = packed(colour);
  if (++colours.met > FEW) fold(colours);
}

void PIXELS::CONVERT::COLOURS::add(
  Colours &colours, const Colour *pixels, Whole count) {
  const Colour *end = pixels + count;
  while (pixels != end) {
    const Colour *other = std::find_if(
      pixels, end, [&](const Colour &one) { return one != *pixels; });
    add(colours, *pixels, Whole(other - pixels));
    pixels = other;
  }
}

auto PIXELS::CONVERT::COLOURS::count(const Colours &colours) -> Whole {
  return colours.cells.empty() ? colours.met : MANY;
}

auto PIXELS::CONVERT::COLOURS::listed(const Colours &colours) -> Vector<Worn> {
  if (!colours.cells.empty()) return means(colours);
  Vector<Tally> tallies;
  for (const Tally &tally : colours.table)
    if (tally.colour != 0) tallies.push_back(tally);
  std::ranges::sort(tallies, {}, &Tally::colour);
  Vector<Worn> worn;
  for (const Tally &tally : tallies)
    worn.push_back(
      {PALETTE::LIGHT::light(unpacked(tally.colour)), tally.count});
  return worn;
}
