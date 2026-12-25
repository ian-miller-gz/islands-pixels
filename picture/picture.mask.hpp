// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.tiles.hpp"

namespace PIXELS::PICTURE {

struct Mask {
  Size size;
  Map<Whole, Rows> tiles;
  auto operator==(const Mask &) const -> Flag = default;
};

using Selection = std::shared_ptr<const Mask>;

auto rows(const Mask &mask, Whole tile) -> Rows;

void put(Mask &mask, Whole tile, const Rows &rows);

auto chosen(const Mask &mask, Cell cell) -> Flag;

auto added(const Mask &one, const Mask &other) -> Mask;

auto less(const Mask &one, const Mask &other) -> Mask;

auto both(const Mask &one, const Mask &other) -> Mask;

auto rest(const Mask &mask) -> Mask;

auto shifted(const Mask &mask, Integer x, Integer y, Size size) -> Mask;

auto regathered(const Mask &mask, Cell from, Whole across, Whole tile) -> Rows;

auto box(const Mask &mask) -> Window;

auto count(const Mask &mask) -> Whole;

auto drawn(const Tile &tile) -> Rows;
auto drawn(const Tiles &tiles) -> Mask;

}  // namespace PIXELS::PICTURE
