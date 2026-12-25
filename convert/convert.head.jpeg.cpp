// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.head.internal.hpp"

namespace {
using namespace PIXELS::CONVERT::HEAD;
using namespace std::string_view_literals;

constexpr Whole TWO = 2, FOUR = 4, MARK = 0xFF, SEEN = 0xE1;
constexpr Whole HIGH = 1, WIDE = 3;

constexpr Whole ALONE = 0x01, AGAIN = 0xD0, SEVEN = 7;
constexpr Whole ENDED = 0xD9, SCANNED = 0xDA;

auto framed(Whole mark) -> Flag {
  return mark >= 0xC0 && mark <= 0xCF && mark != 0xC4 && mark != 0xC8 &&
         mark != 0xCC;
}

auto alone(Whole mark) -> Flag {
  return mark == ::ALONE || (mark >= ::AGAIN && mark <= ::AGAIN + ::SEVEN);
}

constexpr std::string_view EXIF = "Exif\0\0"sv;
constexpr Whole ENTRY = 12, TURNED = 0x0112, VALUE = 8, TURNS = 8;

auto turned(const Reader &part) -> Whole {
  if (!part.bytes.starts_with(::EXIF)) return 1;
  Reader facts = part.from(::EXIF.size());
  facts.large = facts.bytes.starts_with("MM");
  const Reader list = facts.from(facts.number(::FOUR, ::FOUR).value_or(0));
  const Whole count = list.number(0, ::TWO).value_or(0);
  for (Whole each = 0; each < count; ++each) {
    const Reader entry = list.from(::TWO + each * ::ENTRY);
    if (entry.bytes.empty()) break;
    if (entry.number(0, ::TWO) != ::TURNED) continue;
    const Whole turn = entry.number(::VALUE, ::TWO).value_or(1);
    return turn >= 1 && turn <= ::TURNS ? turn : 1;
  }
  return 1;
}

auto marked(const Reader &file, Whole at) -> Whole {
  if (file.number(at, 1) != ::MARK) return file.bytes.size();
  while (file.number(at, 1) == ::MARK) ++at;
  return at;
}

auto sides(const Reader &part, Whole turn) -> Head {
  const auto h = part.number(::HIGH, ::TWO), w = part.number(::WIDE, ::TWO);
  if (!w) return {};
  return {JPEG, *w, *h, turn};
}

}  // namespace

auto PIXELS::CONVERT::HEAD::jpeg(const Reader &file) -> Head {
  const Reader all{file.bytes, true};
  Whole turn = 1;
  for (Whole at = ::marked(all, ::TWO); at < all.bytes.size();) {
    const Whole mark = *all.number(at++, 1);
    if (mark == ::ENDED || mark == ::SCANNED) return {};
    if (!::alone(mark)) {
      const Whole length = all.number(at, ::TWO).value_or(0);
      if (length < ::TWO) return {};
      const Reader part = all.from(at + ::TWO, length - ::TWO);
      if (::framed(mark)) return ::sides(part, turn);
      if (mark == ::SEEN && turn == 1) turn = ::turned(part);
      at += length;
    }
    at = ::marked(all, at);
  }
  return {};
}
