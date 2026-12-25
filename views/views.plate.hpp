// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.surface.hpp"

namespace PIXELS::VIEWS::PLATE {

auto create(PICTURE::Size size) -> Whole;

void write(
  Whole plate, PICTURE::Cell at, PICTURE::Size size, const Vector<Byte> &rows);

struct Placed {
  SURFACE::Rectangle from;
  SURFACE::Rectangle to, crop;
  Float strength = 1.0f;
  Float square = 0.0f;
  Flag smooth = false;
};

void lay(Whole plate, const Placed &placed, GFX::Pass &pass);

void destroy(Whole plate);

void close();

}  // namespace PIXELS::VIEWS::PLATE
