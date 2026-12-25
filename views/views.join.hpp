// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::JOIN {

auto begin(Whole document, const Vector<Whole> &layers) -> Flag;

struct Told {
  Whole layers = 0;
  Flag altered = false;
  Whole frames = 0;
  Float seconds = 0.0f;
};

namespace GET {

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::JOIN
