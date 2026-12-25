// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.names.hpp"

#include <algorithm>
#include <format>

#include <common/unicode.hpp>

namespace {
using namespace PIXELS;
using PALETTE::LETTERS;

constexpr std::string_view DIGITS = "0123456789";
constexpr Whole LONGEST = 9;
constexpr Char GAP = ' ', TAB = '\t';
constexpr unsigned char LEAD = 0xC0, TAIL = 0x80;

struct Parts {
  std::string_view stem;
  Whole number = 1;
};

auto parted(std::string_view name) -> Parts {
  const Whole last = name.find_last_not_of(::DIGITS);
  if (last == std::string_view::npos || last == 0) return {name};
  const std::string_view digits = name.substr(last + 1);
  if (name[last] != ::GAP || digits.empty() || digits.size() > ::LONGEST)
    return {name};
  return {name.substr(0, last), STRING::number<Whole>(String(digits))};
}

auto leads(Char letter) -> Flag {
  return (static_cast<unsigned char>(letter) & ::LEAD) != ::TAIL;
}

auto cut(std::string_view text, Whole letters) -> std::string_view {
  Whole end = 0;
  for (; end < text.size(); ++end)
    if (::leads(text[end]) && letters-- == 0) break;
  text = text.substr(0, end);
  const Whole last = text.find_last_not_of(::GAP);
  return last == std::string_view::npos ? text : text.substr(0, last + 1);
}

}  // namespace

auto PIXELS::PALETTE::NAMES::typed(const String &text) -> String {
  return String(::cut(STRING::trim(text), LETTERS));
}

auto PIXELS::PALETTE::NAMES::clean(const String &text) -> String {
  String kept;
  for (Whole at = 0; at < text.size();) {
    const Flag tab = text[at] == ::TAB;
    const Whole code = tab ? Whole(::GAP) : UNICODE::decode(text, at);
    if (tab) ++at;
    if (code == UNICODE::REPLACEMENT || UNICODE::control(code)) continue;
    kept += UNICODE::encode(code);
  }
  return typed(kept);
}

auto PIXELS::PALETTE::NAMES::next(
  const Vector<String> &names, std::string_view stem) -> String {
  Whole most = 0;
  for (const String &name : names)
    if (const Parts parts = ::parted(name); parts.stem == stem)
      most = std::max(most, parts.number);
  const String number = std::format("{}{}", ::GAP, most + 1);
  const Whole room = LETTERS - number.size();
  if (Whole(std::ranges::count_if(stem, ::leads)) > room)
    return next(names, ::cut(stem, room));
  return String(stem) + number;
}

auto PIXELS::PALETTE::NAMES::free(
  const Vector<String> &names, const String &wanted) -> String {
  const String fitted(::cut(wanted, LETTERS));
  if (!std::ranges::contains(names, fitted)) return fitted;
  return next(names, ::parted(fitted).stem);
}
