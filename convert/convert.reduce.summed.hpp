// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.light.hpp"
#include "convert.reduce.internal.hpp"

namespace PIXELS::CONVERT::REDUCE {

inline void add(Sum &sum, const Sum &part, std::uint64_t share) {
  sum.red += part.red * share;
  sum.green += part.green * share;
  sum.blue += part.blue * share;
  sum.heft += part.heft * share;
  sum.alpha += part.alpha * share;
}

template <typename Weigh>
inline auto summed(
  const PICTURE::Colour *pixels, Whole count, const LIGHT::Level *levels,
  const Weigh &weigh) -> Sum {
  Sum sum;
  for (Whole at = 0; at < count; ++at) {
    const PICTURE::Colour &pixel = pixels[at];
    const std::uint64_t heft = weigh(pixel);
    sum.red += heft * levels[pixel.red];
    sum.green += heft * levels[pixel.green];
    sum.blue += heft * levels[pixel.blue];
    sum.heft += heft;
    sum.alpha += pixel.alpha;
  }
  return sum;
}

constexpr auto squared(PICTURE::Channel one, PICTURE::Channel other) -> Word {
  const std::int32_t apart = one - other;
  return Word(apart * apart);
}

constexpr auto apart(PICTURE::Colour one, PICTURE::Colour other) -> Word {
  return squared(one.red, other.red) + squared(one.green, other.green) +
         squared(one.blue, other.blue);
}

auto weights() -> const std::uint16_t *;

}  // namespace PIXELS::CONVERT::REDUCE
