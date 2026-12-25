// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS::CONVERT;
namespace QUANTIZE = PURE::QUANTIZE;
namespace STAGES = PURE::STAGES;
namespace PATTERN = TOOLS::PATTERN;

auto ranked(PATTERN::Kind kind) -> QUANTIZE::Ranks {
  QUANTIZE::Ranks ranks{PATTERN::SIDE, {}};
  for (Whole at = 0; at < PATTERN::SIDE * PATTERN::SIDE; ++at)
    ranks.rank.push_back(
      PATTERN::rank(kind, at % PATTERN::SIDE, at / PATTERN::SIDE));
  return ranks;
}

auto dithered(const VIEWS::CONVERT::Numbers &now) -> QUANTIZE::Choice {
  if (now.dither == QUANTIZE::NONE) return {};
  const Flag ordered = now.dither == QUANTIZE::ORDERED;
  return {
    now.dither, ordered ? ::ranked(now.kind) : QUANTIZE::Ranks{},
    now.strengths[now.dither]};
}

}  // namespace

auto PIXELS::VIEWS::CONVERT::numbers() -> Numbers & {
  static Numbers numbers;
  return numbers;
}

auto PIXELS::VIEWS::CONVERT::GET::numbers() -> const Numbers & {
  return CONVERT::numbers();
}

auto PIXELS::VIEWS::CONVERT::asked() -> STAGES::Ask {
  const Numbers &now = numbers();
  STAGES::Ask ask;
  ask.size = {now.sides, now.way, now.soft};
  ask.wear = wear();
  if (ask.wear == STAGES::COUNT) ask.count = now.count;
  if (ask.wear == STAGES::CHOSEN) ask.palette = palette();
  if (ask.wear == STAGES::ALL)
    ask.palette = MAKER::GET::image().palette;
  else
    ask.dither = ::dithered(now);
  return ask;
}
