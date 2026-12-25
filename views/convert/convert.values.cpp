// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;
namespace QUANTIZE = PURE::QUANTIZE;
using SESSION::VALUES::Row;

constexpr STRING::Hot DIFFUSION = "diffusion", NOTHING = "none";

template <auto PART, Whole LEAST, Whole MOST>
auto numbered(STRING::Hot key) -> Row {
  return {
    .key = key,
    .first = std::to_string(Whole(Numbers{}.*PART)),
    .get = [](Whole) { return std::to_string(Whole(numbers().*PART)); },
    .set =
      [](Whole, const String &value) {
        const auto number = SESSION::VALUES::held(value, LEAST, MOST);
        auto &part = numbers().*PART;
        if (number)
          part = static_cast<std::remove_reference_t<decltype(part)>>(*number);
        return number.has_value();
      }};
}

template <QUANTIZE::Dither DITHER>
auto strengthened(STRING::Hot key) -> Row {
  return {
    .key = key,
    .first = std::to_string(QUANTIZE::STRENGTHS[DITHER]),
    .get = [](Whole) { return std::to_string(numbers().strengths[DITHER]); },
    .set =
      [](Whole, const String &value) {
        const auto number =
          SESSION::VALUES::held(value, Whole{0}, QUANTIZE::FULL);
        if (number) numbers().strengths[DITHER] = *number;
        return number.has_value();
      }};
}

auto dithered(Whole, const String &value) -> Flag {
  Numbers &now = numbers();
  const auto kind = PATTERNS::named(value);
  const Flag ordered = kind && *kind >= TOOLS::PATTERN::TWO;
  if (!ordered && value != ::DIFFUSION && value != ::NOTHING) return false;
  if (ordered) now.kind = *kind;
  now.dither = ordered                ? QUANTIZE::ORDERED
               : value == ::DIFFUSION ? QUANTIZE::DIFFUSION
                                      : QUANTIZE::NONE;
  return true;
}

const Row ROWS[] = {
  ::numbered<&Numbers::longest, 1, PURE::MOST>("convert.side"),
  ::numbered<&Numbers::locked, 0, 1>("convert.lock"),
  ::numbered<&Numbers::way, 0, PURE::REDUCE::NEAREST>("convert.way"),
  ::numbered<&Numbers::soft, 0, 1>("convert.soft"),
  ::numbered<&Numbers::wear, 0, PURE::STAGES::ALL>("convert.wear"),
  ::numbered<&Numbers::count, QUANTIZE::LEAST, QUANTIZE::MOST>("convert.count"),
  {.key = "convert.palette",
   .get = [](Whole) { return numbers().palette; },
   .set =
     [](Whole, const String &value) {
       numbers().palette = value;
       return true;
     }},
  {.key = "convert.dither",
   .first = ::NOTHING,
   .get = [](Whole) { return VIEWS::CONVERT::GET::dither(); },
   .set = ::dithered},
  ::strengthened<QUANTIZE::ORDERED>("convert.ordered"),
  ::strengthened<QUANTIZE::DIFFUSION>("convert.diffused")};

const Flag filed = std::ranges::all_of(::ROWS, SESSION::VALUES::offer);

}  // namespace
