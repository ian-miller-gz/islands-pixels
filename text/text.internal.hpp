// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "text.hpp"

namespace PIXELS::TEXT {

struct Catalogue {
  Vector<std::pair<String, String>> rows;
  Map<String, Whole> places;
  Map<String, String> missed;
  Whole generation = 0;
};

auto held() -> Catalogue &;

}  // namespace PIXELS::TEXT
