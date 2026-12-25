// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../viewport.hpp"
#include "convert.size.hpp"

namespace PIXELS::CONVERT::PANE {

struct Dress {
  PICTURE::Colour ground, light, dark;
  Whole square = 8;
  auto operator==(const Dress &) const -> Flag = default;
};

struct Look {
  VIEWPORT::Stand stand;
  Whole side = 256;
  Dress dress;
  auto operator==(const Look &) const -> Flag = default;
};

auto before(const Source &source, SIZE::Sides made, const Look &look) -> Raster;

struct Kept {
  SIZE::Sides made;
  Look look;
  Raster image;
};

auto before(
  const Source &source, SIZE::Sides made, const Look &look, Kept &kept)
  -> Raster;

auto after(const Source &made, const Look &look) -> Raster;

auto settled(const VIEWPORT::Stand &stand, SIZE::Sides made, Whole side)
  -> VIEWPORT::Stand;

auto resized(
  const VIEWPORT::Stand &stand, SIZE::Sides from, SIZE::Sides to, Whole side)
  -> VIEWPORT::Stand;

auto pulled(
  const VIEWPORT::Stand &stand, SIZE::Sides made, Whole side,
  VIEWPORT::Point by) -> VIEWPORT::Stand;

auto turned(
  const VIEWPORT::Stand &stand, SIZE::Sides made, Whole side,
  VIEWPORT::Point at, Integer turns) -> VIEWPORT::Stand;

}  // namespace PIXELS::CONVERT::PANE
