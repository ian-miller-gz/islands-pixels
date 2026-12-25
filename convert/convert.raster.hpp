// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "../picture.hpp"

namespace PIXELS::CONVERT {

constexpr Whole MOST = PICTURE::MOST;

struct Raster {
  Whole w = 0, h = 0;
  Vector<PICTURE::Colour> pixels;
};

struct Rows {
  Whole from = 0, count = NONE;
};

using Held = std::shared_ptr<const Raster>;

struct Source {
  Raster full;
  Vector<Raster> halves;
  Whole w = 0, h = 0;
};

auto source(Raster raster, Whole turn) -> Source;

auto blank(PICTURE::Size size) -> Raster;

auto held(const Rows &rows, Whole h) -> Rows;

auto bands(Whole h, Whole parts) -> Vector<Rows>;

void put(Raster &raster, Whole place, const PICTURE::Tile &tile);

auto flat(const PICTURE::Tiles &tiles) -> Raster;

auto picture(const Raster &raster, const PALETTE::Palette &palette)
  -> PICTURE::Picture;

}  // namespace PIXELS::CONVERT
