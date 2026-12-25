// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "viewport.hpp"

namespace {
using namespace PIXELS;

auto floored(Float at) -> Integer { return Integer(std::floor(at)); }

auto raised(Float at) -> Integer { return Integer(std::ceil(at)); }

auto held(PICTURE::Cell cell, PICTURE::Size size) -> PICTURE::Cell {
  return {
    std::clamp(cell.x, Integer{0}, Integer(size.w)),
    std::clamp(cell.y, Integer{0}, Integer(size.h))};
}

}  // namespace

auto PIXELS::VIEWPORT::walled(Point middle, Size picture) -> Point {
  return {
    std::clamp(middle.x, 0.0f, Float(picture.w)),
    std::clamp(middle.y, 0.0f, Float(picture.h))};
}

auto PIXELS::VIEWPORT::cell(Point at) -> Cell {
  return {::floored(at.x), ::floored(at.y)};
}

auto PIXELS::VIEWPORT::inside(Cell cell, Size picture) -> Flag {
  return cell.x >= 0 && cell.y >= 0 && cell.x < Integer(picture.w) &&
         cell.y < Integer(picture.h);
}

auto PIXELS::VIEWPORT::whole(const Window &window, Size picture)
  -> PICTURE::Window {
  const auto &[from, to] = window;
  return {
    ::held({::floored(from.x), ::floored(from.y)}, picture),
    ::held({::raised(to.x), ::raised(to.y)}, picture)};
}
