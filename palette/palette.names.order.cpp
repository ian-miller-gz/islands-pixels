// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>
#include <tuple>

#include "palette.names.hpp"

namespace {

auto digit(Char sign) -> Flag {
  return std::isdigit(static_cast<unsigned char>(sign)) != 0;
}

auto small(Char sign) -> Char {
  return Char(std::tolower(static_cast<unsigned char>(sign)));
}

auto counted(const String &text, Whole &at) -> std::string_view {
  while (at < text.size() && text[at] == '0') ++at;
  const Whole from = at;
  while (at < text.size() && ::digit(text[at])) ++at;
  return std::string_view(text).substr(from, at - from);
}

auto compared(const String &one, const String &two) -> Integer {
  Whole here = 0, there = 0;
  while (here < one.size() && there < two.size()) {
    if (::digit(one[here]) && ::digit(two[there])) {
      const auto first = ::counted(one, here), second = ::counted(two, there);
      const auto order =
        std::tuple(first.size(), first) <=> std::tuple(second.size(), second);
      if (order != 0) return order < 0 ? -1 : 1;
      continue;
    }
    const auto left = static_cast<unsigned char>(::small(one[here++]));
    const auto right = static_cast<unsigned char>(::small(two[there++]));
    if (left != right) return left < right ? -1 : 1;
  }
  return Integer(one.size() - here > 0) - Integer(two.size() - there > 0);
}

}  // namespace

auto PIXELS::PALETTE::NAMES::before(const String &one, const String &two)
  -> Flag {
  const Integer order = ::compared(one, two);
  return order == 0 ? one < two : order < 0;
}

auto PIXELS::PALETTE::NAMES::folded(String text) -> String {
  std::ranges::transform(text, text.begin(), ::small);
  return text;
}
