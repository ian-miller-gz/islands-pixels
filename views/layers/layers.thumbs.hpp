// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <set>

#include "layers.internal.hpp"

namespace PIXELS::VIEWS::LAYERS::THUMBS {

constexpr Whole WIDE = 1024;
constexpr Float SIDE = 32.0f;

struct Slot {
  Whole document = 0, layer = 0;
  PICTURE::Size size;
  std::set<Whole> owed;
  Vector<Byte> cell;
  Flag written = false;
  Whole seen = 0;
};

struct Store {
  Whole plate = 0;
  Whole side = 0;
  Whole turn = 0;
  Vector<Slot> slots;
};
auto store() -> Store &;

auto found(Whole document, Whole layer) -> Whole;

auto corner(Whole slot) -> PICTURE::Cell;

auto showing() -> Vector<Whole>;

}  // namespace PIXELS::VIEWS::LAYERS::THUMBS
