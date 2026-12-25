// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.lay.solid.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

using Word = std::uint32_t;
using Line = std::array<Word, SIDE>;
using Sum = std::uint16_t;

constexpr Sum WHOLE = PALETTE::WHOLE;
constexpr Word ALPHA = std::bit_cast<Word>(Colour{0, 0, 0, PALETTE::WHOLE});
constexpr Whole HALF = 16, QUARTER = 8;

auto line(const Colour *row) -> Line {
  Line line;
  std::memcpy(line.data(), row, sizeof(line));
  return line;
}

auto opaque(const Line &line) -> Flag {
  Word all = ALPHA;
  for (const Word word : line) all &= word;
  return all == ALPHA;
}

auto parted(Line &line) -> Line {
  Line alphas;
  for (Whole x = 0; x < SIDE; ++x) {
    const Word alpha = line[x] & ALPHA, pair = alpha | alpha >> QUARTER;
    alphas[x] = pair | pair >> HALF;
    line[x] |= ALPHA;
  }
  return alphas;
}

void mixed(Line top, const Line &under, Line &made) {
  const Line alphas = ::parted(top);
  const auto *above = reinterpret_cast<const Channel *>(alphas.data());
  const auto *one = reinterpret_cast<const Channel *>(top.data());
  const auto *other = reinterpret_cast<const Channel *>(under.data());
  auto *to = reinterpret_cast<Channel *>(made.data());
  for (Whole at = 0; at < sizeof(Line); ++at) {
    const Sum sum = one[at] * above[at] + other[at] * (WHOLE - above[at]);
    to[at] = Channel(Sum(sum + WHOLE / 2) / WHOLE);
  }
}

void put(const Line &made, Colour *under, Flag &changed) {
  changed = changed || std::memcmp(made.data(), under, sizeof(made)) != 0;
  std::memcpy(under, made.data(), sizeof(made));
}

}  // namespace

auto PIXELS::PICTURE::SOLID::laid(
  const Colour *top, Colour *under, Row chosen, Flag &changed) -> Flag {
  const Line colours = ::line(top);
  if (chosen == ~Row{0} && ::opaque(colours))
    return ::put(colours, under, changed), true;
  const Line before = ::line(under);
  if (!::opaque(before)) return false;
  Line made;
  ::mixed(colours, before, made);
  for (Row left = ~chosen; left != 0; left &= left - 1) {
    const Whole x = Whole(std::countr_zero(left));
    made[x] = before[x];
  }
  ::put(made, under, changed);
  return true;
}
