// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <cstdint>

#include <common.hpp>

namespace PIXELS::PICTURE {

constexpr Whole SIDE = 64;
constexpr Whole MOST = 4096;
constexpr Whole TILES = 4096;

struct Size {
  Whole w = 0, h = 0;
  auto operator==(const Size &) const -> Flag = default;
};

struct Cell {
  Integer x = 0, y = 0;
  auto operator==(const Cell &) const -> Flag = default;
};

struct Window {
  Cell from, to;
};

struct Lattice {
  Whole w = 16, h = 16, x = 0, y = 0;
  auto operator==(const Lattice &) const -> Flag = default;
};

using Row = std::uint64_t;
using Rows = std::array<Row, SIDE>;

constexpr auto full() -> Rows {
  Rows rows{};
  rows.fill(~Row{0});
  return rows;
}
constexpr Rows FULL = full();

auto floored(Integer value, Integer by) -> Integer;

auto across(Size size) -> Whole;

auto tiles(Size size) -> Whole;

auto seat(Size size, Cell cell) -> Whole;

auto corner(Size size, Whole tile) -> Cell;

auto met(Size size, const Window &window) -> Vector<Whole>;

auto window(Size size) -> Window;

auto inside(Size size, Whole tile) -> Rows;

}  // namespace PIXELS::PICTURE
