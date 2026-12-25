// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::COMPOSITE {

auto laid(
  PICTURE::Colour top, PICTURE::Colour under, PICTURE::Blend blend,
  PICTURE::Channel opacity) -> PICTURE::Colour;

auto own(
  const PICTURE::Picture &picture, const PICTURE::Layer &layer, Whole tile)
  -> PICTURE::Tile;

struct Run {
  Whole from = 0, count = PICTURE::LAYERS;
};

auto tile(const PICTURE::Picture &picture, Whole tile, const Run &run = {})
  -> PICTURE::Tile;

auto colour(const PICTURE::Picture &picture, PICTURE::Cell cell)
  -> PICTURE::Colour;

auto aimed(const PICTURE::Picture &picture, PICTURE::Cell cell)
  -> PICTURE::Colour;

auto reader(PICTURE::Picture picture, Flag shown) -> PICTURE::SEARCH::Reader;

auto digest(const PICTURE::Picture &picture) -> Word;

}  // namespace PIXELS::COMPOSITE
