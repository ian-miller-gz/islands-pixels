// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.hpp"

namespace PIXELS::PALETTE::MACHINE {

struct Machine {
  String id, name;
  Palette set;
  Whole red = 8, green = 8, blue = 8;
};

auto held(const Machine &machine, Colour colour) -> Colour;

auto fitted(Palette palette) -> Palette;

auto moved(const Palette &palette, const String &id) -> Palette;

void stand(Vector<Machine> machines);

namespace GET {

auto machines() -> const Vector<Machine> &;

auto machine(const String &id) -> const Machine *;

}  // namespace GET

}  // namespace PIXELS::PALETTE::MACHINE
