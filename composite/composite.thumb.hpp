// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::COMPOSITE::THUMB {

auto fit(PICTURE::Size size, Whole side) -> PICTURE::Size;

struct Part {
  Whole x = 0, y = 0, w = 0, h = 0;
  auto operator==(const Part &) const -> Flag = default;
};

auto part(PICTURE::Size size, Whole side, Whole tile) -> Part;

auto covered(PICTURE::Size size, PICTURE::Size fit, const Part &part)
  -> PICTURE::Window;

auto read(PICTURE::Size size, Whole side, const Part &part) -> Vector<Whole>;

void lay(
  const PICTURE::Layer &layer, PICTURE::Size size, const Part &part,
  Vector<Byte> &cell, Whole side);

}  // namespace PIXELS::COMPOSITE::THUMB
