// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <functional>

#include <common.hpp>

namespace PIXELS::CONVERT {

using Part = std::function<Flag(Whole part)>;

using Share = std::function<Flag(Whole parts, const Part &part)>;

constexpr Whole PARTS = 4;

constexpr auto parts(Whole count, Whole least) -> Whole {
  return std::clamp<Whole>(count / least, 1, PARTS);
}

inline auto each(Whole parts, const Part &part) -> Flag {
  Flag made = true;
  for (Whole at = 0; at < parts; ++at) made = part(at) && made;
  return made;
}

}  // namespace PIXELS::CONVERT
