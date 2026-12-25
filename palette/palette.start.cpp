// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>
#include <span>

#include "palette.change.hpp"

namespace {
using namespace PIXELS::PALETTE;

constexpr Whole GREYS = 8;
constexpr Whole RED = 16, GREEN = 8;

constexpr Word COLOURS[] = {
  0x000000, 0x292929, 0x484848, 0x696969, 0x8c8c8c, 0xb1b1b1, 0xd7d7d7,
  0xffffff, 0x622539, 0xaa3f50, 0xe66f66, 0xffb7a0, 0x64281a, 0xa74909,
  0xda7e21, 0xf0c189, 0x674103, 0x977004, 0xc4a601, 0xe8dd97, 0x034933,
  0x067e42, 0x5fae52, 0xb8d798, 0x034554, 0x077783, 0x0faeaf, 0x83ded1,
  0x37356b, 0x4a61b9, 0x5a98f3, 0x9dd1ff};

auto made(STRING::Hot name, std::span<const Word> colours) -> Palette {
  Palette palette{name, {}};
  for (const Word colour : colours)
    palette.swatches.push_back(
      {Channel(colour >> ::RED),
       Channel(colour >> ::GREEN),
       Channel(colour),
       {}});
  return palette;
}

}  // namespace

auto PIXELS::PALETTE::ramps() -> const Palette& {
  static const Palette ramps = ::made("Ramps", ::COLOURS);
  return ramps;
}

auto PIXELS::PALETTE::greys() -> const Palette& {
  static const Palette greys = ::made("Greys", {::COLOURS, ::GREYS});
  return greys;
}
