// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../picture.hpp"

namespace PIXELS::VIEWS::GRID {

struct Shown {
  Flag pixels = true, cells = false;
};

void show(Whole region, const Shown &shown);

void pull(Whole document, const PICTURE::Lattice &cell);

void land();

auto drop() -> Flag;

namespace GET {

auto shown(Whole region) -> Shown;

auto drawn(Whole region) -> Shown;

auto lattice(Whole document) -> PICTURE::Lattice;

auto pulled() -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::GRID
