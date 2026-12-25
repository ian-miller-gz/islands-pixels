// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>

#include "convert.quantize.choose.hpp"
#include "convert.quantize.match.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT::QUANTIZE;
using PALETTE::Channel;
using PALETTE::OKLAB::LANES;

constexpr Whole ROOM = 16384;
constexpr Word SPREAD = 0x9e3779b9;
constexpr Whole BITS = 32 - std::countr_zero(ROOM);

auto numbered(PALETTE::Colour colour) -> Word {
  colour.alpha = PALETTE::WHOLE;
  return std::bit_cast<Word>(colour);
}

auto slot(Word number) -> Whole { return Word(number * ::SPREAD) >> ::BITS; }

struct Waiting {
  std::array<Whole, LANES> places{};
  Whole count = 0;
};

auto ranked(const Matching &matching, Whole place) -> Whole {
  const auto &[side, rank] = matching.choice.ranks;
  const Whole x = place - matching.row * matching.source->w;
  return rank[matching.row % side * side + x % side];
}

void settle(Matching &matching, Waiting &waiting) {
  if (waiting.count == 0) return;
  auto &[colours, chosen, choices] = matching.kept;
  std::array<PALETTE::Colour, LANES> asked{};
  for (Whole lane = 0; lane < waiting.count; ++lane)
    asked[lane] = matching.source->pixels[waiting.places[lane]];
  choose(matching, asked, choices);
  for (Whole lane = 0; lane < waiting.count; ++lane) {
    const Whole place = waiting.places[lane];
    const Word number = ::numbered(asked[lane]);
    const Whole at = ::slot(number);
    colours[at] = number;
    for (Whole level = 0; level < matching.levels; ++level)
      chosen[at * matching.levels + level] = choices[level][lane];
    wear(matching, place, choices[::ranked(matching, place)][lane]);
  }
  waiting.count = 0;
}

}  // namespace

void PIXELS::CONVERT::QUANTIZE::ordered(Matching &matching) {
  const auto &[w, h, pixels] = *matching.source;
  auto &[colours, chosen, choices] = matching.kept;
  if (colours.empty()) {
    colours.resize(::ROOM);
    chosen.resize(::ROOM * matching.levels);
  }
  ::Waiting waiting;
  for (Whole place = matching.row * w; place < (matching.row + 1) * w;
       ++place) {
    if (pixels[place].alpha == 0) continue;
    const Word number = ::numbered(pixels[place]);
    const Whole at = ::slot(number);
    if (colours[at] == number) {
      const Whole rank = ::ranked(matching, place);
      wear(matching, place, chosen[at * matching.levels + rank]);
      continue;
    }
    waiting.places[waiting.count++] = place;
    if (waiting.count == LANES) ::settle(matching, waiting);
  }
  ::settle(matching, waiting);
}
