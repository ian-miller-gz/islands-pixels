// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <climits>
#include <string_view>

#include <common/unicode.hpp>

#include "palette.file.hpp"
#include "palette.names.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot ENDING = ".gpl";
constexpr std::string_view REFUSED = "/\\:*?\"<>|";
constexpr Char INSTEAD = '-', DOT = '.';
constexpr Whole BYTES = 200;

constexpr std::string_view DEVICES[] = {
  "con",  "prn",  "aux",  "nul",  "com1", "com2", "com3", "com4",
  "com5", "com6", "com7", "com8", "com9", "lpt1", "lpt2", "lpt3",
  "lpt4", "lpt5", "lpt6", "lpt7", "lpt8", "lpt9"};

auto taken(Whole code) -> String {
  const Flag refused =
    UNICODE::control(code) || code == UNICODE::REPLACEMENT ||
    (code <= Whole(CHAR_MAX) && ::REFUSED.contains(static_cast<Char>(code)));
  return refused ? String(1, ::INSTEAD) : UNICODE::encode(code);
}

}  // namespace

auto PIXELS::PALETTE::FILING::fitted(const String &wanted) -> String {
  String name;
  for (Whole at = 0; at < wanted.size();) {
    const String letter = ::taken(UNICODE::decode(wanted, at));
    if (name.size() + letter.size() > ::BYTES) break;
    name += letter;
  }
  if (name.empty() || name.front() == ::DOT)
    name.replace(0, name.empty() ? 0 : 1, 1, ::INSTEAD);
  const Whole dot = std::min(name.find(::DOT), name.size());
  if (std::ranges::contains(::DEVICES, NAMES::folded(name.substr(0, dot))))
    name.insert(dot, 1, ::INSTEAD);
  return name;
}

auto PIXELS::PALETTE::FILING::named(const String &palette) -> String {
  return fitted(NAMES::typed(palette)) + ::ENDING;
}
