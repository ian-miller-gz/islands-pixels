// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../session.hpp"

namespace PIXELS::VIEWS::CONVERSION {

auto begin(const PIXELS::CONVERT::REDUCE::Choice &choice) -> String;

auto begin(SESSION::CONVERT::Wanted wanted) -> String;

struct Told {
  Flag working = false;
  Whole frames = 0;
  Float seconds = 0.0f;
};

namespace GET {

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::CONVERSION
