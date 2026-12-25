// SPDX-License-Identifier: AGPL-3.0-or-later
#include <limits>

#include "convert.colours.internal.hpp"
#include "convert.light.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using COLOURS::Cell;
using PALETTE::Channel;

constexpr Whole SIDE = 64;
constexpr Whole WIDE = (PALETTE::WHOLE + 1) / SIDE;
constexpr double BRIGHTEST = std::numeric_limits<LIGHT::Level>::max();

auto place(PALETTE::Colour colour) -> Whole {
  return (colour.red / ::WIDE * ::SIDE + colour.green / ::WIDE) * ::SIDE +
         colour.blue / ::WIDE;
}

auto mean(std::uint64_t sum, Whole count) -> Float {
  return Float(double(sum) / (double(count) * ::BRIGHTEST));
}

}  // namespace

void PIXELS::CONVERT::COLOURS::gather(
  Colours &colours, PALETTE::Colour colour, Whole count) {
  Cell &cell = colours.cells[::place(colour)];
  const auto light = [count](Channel channel) {
    return std::uint64_t{LIGHT::level(channel)} * count;
  };
  cell.red += light(colour.red);
  cell.green += light(colour.green);
  cell.blue += light(colour.blue);
  cell.count += count;
}

void PIXELS::CONVERT::COLOURS::fold(Colours &colours) {
  colours.cells.resize(::SIDE * ::SIDE * ::SIDE);
  for (const Tally &tally : colours.table)
    if (tally.colour != 0) gather(colours, unpacked(tally.colour), tally.count);
  colours.table = {};
}

auto PIXELS::CONVERT::COLOURS::means(const Colours &colours) -> Vector<Worn> {
  Vector<Worn> worn;
  for (const auto &[red, green, blue, count] : colours.cells)
    if (count != 0)
      worn.push_back(
        {{::mean(red, count), ::mean(green, count), ::mean(blue, count)},
         count});
  return worn;
}
