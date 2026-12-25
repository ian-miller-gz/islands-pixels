// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.hpp"
#include "../cartridge.hpp"

namespace PIXELS::PALETTE {

constexpr Whole ACROSS = 8;

auto added(const Palette &palette, const Swatch &swatch, Whole gap) -> Palette;

auto removed(const Palette &palette, Whole at) -> Palette;

auto moved(const Palette &palette, Whole from, Whole gap) -> Palette;

auto followed(Whole at, Whole from, Whole gap) -> Whole;

auto lent(const Palette &palette, Whole from, Whole gap) -> Palette;

auto joined(const Palette &palette, const Vector<Swatch> &swatches, Whole gap)
  -> Palette;

auto found(const Palette &palette, Colour colour, Whole hint) -> Whole;

auto nearest(const Palette &palette, Colour colour) -> Whole;

struct Turned {
  Colour from, to;
  Flag any = false;
};

auto turned(const Palette &before, const Palette &after) -> Turned;

auto dark(Colour colour) -> Flag;

auto colour(const Swatch &swatch) -> Colour;

auto swatch(Colour colour) -> Swatch;

auto ramps() -> const Palette &;

auto greys() -> const Palette &;

}  // namespace PIXELS::PALETTE
