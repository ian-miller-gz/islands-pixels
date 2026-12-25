// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::SPLIT {

struct Cross {
  STRING::Hot page = "";
  String id;
};

namespace GET {

auto cross(Whole region, Whole number) -> Cross;

}  // namespace GET

}  // namespace PIXELS::VIEWS::SPLIT
