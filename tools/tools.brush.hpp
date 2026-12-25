// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../viewport.hpp"

namespace PIXELS::TOOLS::BRUSH {

constexpr Whole MOST = 64;
constexpr Whole FINE = 16;
constexpr Whole COARSE = 4;

using Point = VIEWPORT::Point;

struct Path {
  PICTURE::Tip tip;
  Flag corner = false;
  Vector<PICTURE::Cell> last;
  Flag fresh = false;
  PICTURE::Mask mask;
};

auto seat(Point at, Whole size) -> PICTURE::Cell;

auto along(Path &path, Point to) -> Vector<Whole>;

auto straight(Path &path, Point from, Point to) -> Vector<Whole>;

auto larger(Whole size) -> Whole;

auto smaller(Whole size) -> Whole;

}  // namespace PIXELS::TOOLS::BRUSH
