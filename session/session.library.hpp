// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../palette.hpp"

namespace PIXELS::SESSION::LIBRARY {

enum Group { OWN, FOUR, EIGHT, SIXTEEN, MIDDLE, MANY, MACHINES, GROUPS };

struct Offer {
  Group group = OWN;
  String file;
  PALETTE::Palette palette;
};

auto free(const String &name) -> String;

auto found(const PALETTE::Palette &palette) -> Whole;

auto own(const String &name) -> const Offer *;

namespace GET {

auto offers() -> const Vector<Offer> &;

auto turns() -> Whole;

}  // namespace GET

}  // namespace PIXELS::SESSION::LIBRARY
