// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>

#include "convert.head.internal.hpp"

namespace {
using namespace PIXELS::CONVERT::HEAD;
using namespace std::string_view_literals;

constexpr Whole EIGHT = 8, FOUR = 4, TWO = 2;

constexpr Whole NAMED = 12, WIDE = 16, HIGH = 20;

auto png(const Reader &file) -> Head {
  const Reader stated{file.bytes, true};
  const auto w = stated.number(::WIDE, ::FOUR),
             h = stated.number(::HIGH, ::FOUR);
  if (!h || file.bytes.substr(::NAMED, ::FOUR) != "IHDR") return {};
  return {PNG, *w, *h};
}

constexpr Whole FACTS = 14, BRIEF = 12, FULL = 40, PLACE = 4;

auto height(Whole stated) -> Whole {
  return Whole(std::llabs(int32_t(uint32_t(stated))));
}

auto bmp(const Reader &file) -> Head {
  const Reader facts = file.from(::FACTS);
  const Whole length = facts.number(0, ::FOUR).value_or(0);
  if (length != ::BRIEF && length < ::FULL) return {};
  const Whole each = length == ::BRIEF ? ::TWO : ::FOUR;
  const auto w = facts.number(::PLACE, each),
             h = facts.number(::PLACE + each, each);
  if (!h) return {};
  return {BMP, *w, each == ::FOUR ? ::height(*h) : *h};
}

struct Sign {
  std::string_view bytes;
  Head (*read)(const Reader &file);
};
constexpr Sign SIGNS[] = {
  {"\x89PNG\r\n\x1A\n"sv, ::png}, {"BM"sv, ::bmp}, {"\xFF\xD8\xFF"sv, jpeg}};

}  // namespace

auto PIXELS::CONVERT::HEAD::Reader::number(Whole at, Whole count) const
  -> std::optional<Whole> {
  if (at > bytes.size() || bytes.size() - at < count) return {};
  Whole value = 0;
  for (Whole each = 0; each < count; ++each) {
    const Whole place = large ? each : count - 1 - each;
    value = value << ::EIGHT | static_cast<unsigned char>(bytes[at + place]);
  }
  return value;
}

auto PIXELS::CONVERT::HEAD::Reader::from(Whole at, Whole most) const -> Reader {
  if (at > bytes.size()) return {{}, large};
  return {bytes.substr(at, most), large};
}

auto PIXELS::CONVERT::HEAD::read(const Vector<Byte> &file) -> Head {
  const Reader all{{file.data(), file.size()}};
  Head head;
  for (const Sign &sign : ::SIGNS)
    if (all.bytes.starts_with(sign.bytes)) head = sign.read(all);
  if (head.form == NEITHER) head = tga(all);
  return head.w == 0 || head.h == 0 ? Head{} : head;
}
