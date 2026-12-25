// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <numeric>

#include "export.deflate.internal.hpp"

namespace {
using namespace PIXELS::EXPORT::DEFLATE;

struct Weight {
  Whole count = 0;
  Flag packed = false;
};
using Level = Vector<Weight>;

auto used(const Vector<Whole> &counts) -> Vector<Whole> {
  Vector<Whole> symbols(counts.size());
  std::iota(symbols.begin(), symbols.end(), Whole{0});
  std::erase_if(symbols, [&](Whole symbol) { return counts[symbol] == 0; });
  std::ranges::stable_sort(
    symbols, {}, [&](Whole symbol) { return counts[symbol]; });
  return symbols;
}

auto packed(const Level &symbols, const Level &before) -> Level {
  Level pairs, level;
  for (Whole each = 1; each < before.size(); each += 2)
    pairs.push_back({before[each - 1].count + before[each].count, true});
  std::ranges::merge(
    symbols, pairs, std::back_inserter(level), {}, &Weight::count,
    &Weight::count);
  return level;
}

auto levels(const Level &symbols, Whole most) -> Vector<Level> {
  Vector<Level> all{symbols};
  while (all.size() < most) all.push_back(::packed(symbols, all.back()));
  return all;
}

auto turned(Whole code, Whole length) -> Whole {
  Whole back = 0;
  for (Whole bit = 0; bit < length; ++bit) back = back << 1 | (code >> bit & 1);
  return back;
}

}  // namespace

auto PIXELS::EXPORT::DEFLATE::lengths(const Vector<Whole> &counts, Whole most)
  -> Vector<Whole> {
  const Vector<Whole> symbols = ::used(counts);
  Level leaves;
  for (const Whole symbol : symbols) leaves.push_back({counts[symbol]});
  const Vector<Level> all = ::levels(leaves, most);
  Vector<Whole> found(counts.size());
  Whole taken = 2 * symbols.size() - 2;
  for (auto level = all.rbegin(); level != all.rend(); ++level) {
    const Whole pairs = Whole(
      std::count_if(
        level->begin(), level->begin() + std::ptrdiff_t(taken),
        [](const Weight &weight) { return weight.packed; }));
    for (Whole each = 0; each < taken - pairs; ++each) ++found[symbols[each]];
    taken = 2 * pairs;
  }
  return found;
}

auto PIXELS::EXPORT::DEFLATE::codes(const Vector<Whole> &lengths)
  -> Vector<Whole> {
  Vector<Whole> found(lengths.size());
  Whole code = 0;
  for (Whole length = 1; length <= std::ranges::max(lengths); ++length) {
    for (Whole symbol = 0; symbol < lengths.size(); ++symbol)
      if (lengths[symbol] == length) found[symbol] = ::turned(code++, length);
    code <<= 1;
  }
  return found;
}

auto PIXELS::EXPORT::DEFLATE::coded(Vector<Whole> counts, Whole most) -> Code {
  while (std::ranges::count(counts, Whole{0}) + 2 > std::ssize(counts))
    *std::ranges::find(counts, Whole{0}) = 1;
  Code code{lengths(counts, most), {}};
  code.codes = codes(code.lengths);
  return code;
}
