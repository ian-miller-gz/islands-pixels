// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.hpp"

namespace PIXELS::COMPOSITE {

struct Sheet {
  PICTURE::Tile tile;
  PICTURE::Channel opacity = PALETTE::WHOLE;
  PICTURE::Blend blend = PICTURE::NORMAL;
  auto operator==(const Sheet &) const -> Flag = default;
};

using Stack = Vector<Sheet>;

auto stack(const PICTURE::Picture &picture, Whole tile, const Run &run)
  -> Stack;

auto laid(const Stack &stack) -> PICTURE::Tile;

void lay(PICTURE::Pixels &under, const Sheet &sheet);

}  // namespace PIXELS::COMPOSITE
