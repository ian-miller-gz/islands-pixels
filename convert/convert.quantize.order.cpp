// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <bit>
#include <limits>
#include <numeric>
#include <utility>

#include "convert.quantize.internal.hpp"

namespace {

constexpr Whole DIGIT = 8, BITS = std::numeric_limits<Word>::digits;
constexpr Whole VALUES = Whole{1} << DIGIT;
constexpr Word SIGN = Word{1} << (BITS - 1);

auto numbered(Float value) -> Word {
  const Word bits = std::bit_cast<Word>(value);
  return (bits & ::SIGN) != 0 ? ~bits : bits | ::SIGN;
}

void order(Vector<Word> &places, const Vector<Word> &numbers, Whole digit) {
  const auto value = [digit](Word number) {
    return number >> digit & (::VALUES - 1);
  };
  std::array<Whole, ::VALUES> counts{}, next{};
  for (const Word number : numbers) ++counts[value(number)];
  std::exclusive_scan(counts.begin(), counts.end(), next.begin(), Whole{0});
  Vector<Word> made(places.size());
  for (const Word place : places) made[next[value(numbers[place])]++] = place;
  places = std::move(made);
}

}  // namespace

auto PIXELS::CONVERT::QUANTIZE::ordered(const Vector<Float> &values)
  -> Vector<Word> {
  Vector<Word> numbers, places(values.size());
  for (const Float value : values) numbers.push_back(::numbered(value));
  std::iota(places.begin(), places.end(), Word{0});
  for (Whole digit = 0; digit < ::BITS; digit += ::DIGIT)
    ::order(places, numbers, digit);
  return places;
}
