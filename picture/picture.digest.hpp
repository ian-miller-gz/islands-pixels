// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.hpp"

namespace PIXELS::PICTURE {

auto checksum(const Byte *bytes, Whole count, Word before = 0) -> Word;

auto digest(const Picture &picture) -> Word;

auto digest(const Mask &mask) -> Word;

struct Worn {
  Colour colour;
  Whole count = 0;
};

auto worn(const Tile &tile) -> Vector<Worn>;

}  // namespace PIXELS::PICTURE
