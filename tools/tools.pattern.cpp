// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.pattern.hpp"

namespace {
using namespace PIXELS;

constexpr Whole STEP = 4;
constexpr Whole ORDER[STEP] = {0, 2, 1, 3};

struct Ranked {
  Whole levels = 1;
  auto (*rank)(Whole x, Whole y) -> Whole = nullptr;
};

auto flat(Whole, Whole) -> Whole { return 0; }

template <Whole SIDE>
auto squared(Whole x, Whole y) -> Whole {
  return PALETTE::BAYER::rank(SIDE, x, y);
}

auto across(Whole x, Whole y) -> Whole {
  return ::STEP * ::ORDER[y % ::STEP] + ::ORDER[x % ::STEP];
}

auto down(Whole x, Whole y) -> Whole { return ::across(y, x); }

auto slanted(Whole x, Whole y) -> Whole {
  return ::STEP * ((x + y) % ::STEP) + ::ORDER[x % ::STEP];
}

constexpr Ranked PATTERNS[TOOLS::PATTERN::KINDS] = {
  {1, ::flat},        {1, ::flat},    {4, ::squared<2>}, {16, ::squared<4>},
  {64, ::squared<8>}, {16, ::across}, {16, ::down},      {16, ::slanted}};

}  // namespace

auto PIXELS::TOOLS::PATTERN::levels(Kind kind) -> Whole {
  return ::PATTERNS[kind].levels;
}

auto PIXELS::TOOLS::PATTERN::rank(Kind kind, Whole x, Whole y) -> Whole {
  return ::PATTERNS[kind].rank(x, y);
}

auto PIXELS::TOOLS::PATTERN::rows(Kind kind, Whole level) -> PICTURE::Rows {
  PICTURE::Rows rows{};
  for (Whole y = 0; y < PICTURE::SIDE; ++y)
    for (Whole x = 0; x < PICTURE::SIDE; ++x)
      rows[y] |= PICTURE::Row(rank(kind, x, y) < level) << x;
  return rows;
}
