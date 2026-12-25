// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>

#include "convert.head.internal.hpp"

namespace {
using namespace PIXELS::CONVERT::HEAD;

constexpr Whole HEAD = 18, TWO = 2, EIGHT = 8;
constexpr Whole INDEXED = 1, COLOURS = 2, GREYS = 3, PACKED = 8;

struct Facts {
  Whole named = 0, mapped = 0, kind = 0;
  Whole colours = 0, coloured = 0;
  Whole w = 0, h = 0, bits = 0, way = 0;
  Flag packed = false;
};

struct Depths {
  Whole kind = 0;
  std::array<Whole, 4> bits{};
};
constexpr Depths DEPTHS[] = {
  {::INDEXED, {8, 16}}, {::COLOURS, {15, 16, 24, 32}}, {::GREYS, {8, 16}}};
constexpr Whole MAPPED[] = {15, 16, 24, 32};

auto facts(const Reader &file) -> Facts {
  const auto at = [&](Whole place, Whole count = 1) {
    return file.number(place, count).value_or(0);
  };
  Facts told{at(0),         at(1),         at(2),  at(5, ::TWO), at(7),
             at(12, ::TWO), at(14, ::TWO), at(16), at(17)};
  told.packed = told.kind > ::PACKED;
  if (told.packed) told.kind -= ::PACKED;
  return told;
}

auto sound(const Facts &facts) -> Flag {
  constexpr Whole KEPT = 0xC0, OPAQUE = 0x0F;
  const auto *depths = std::ranges::find(::DEPTHS, facts.kind, &Depths::kind);
  if (depths == std::end(::DEPTHS) || facts.bits == 0) return false;
  if (!std::ranges::contains(depths->bits, facts.bits)) return false;
  if (facts.mapped != (facts.kind == ::INDEXED ? 1 : 0)) return false;
  if (facts.mapped == 1 && facts.colours == 0) return false;
  if (facts.mapped == 1 && !std::ranges::contains(::MAPPED, facts.coloured))
    return false;
  return (facts.way & KEPT) == 0 && (facts.way & OPAQUE) <= ::EIGHT;
}

auto deep(Whole bits) -> Whole { return (bits + ::EIGHT - 1) / ::EIGHT; }

auto unpacked(const Reader &rest, Whole pixels, Whole deep) -> Flag {
  constexpr Whole SAME = 0x80, COUNT = 0x7F;
  for (Whole at = 0; pixels > 0;) {
    const auto packet = rest.number(at, 1);
    if (!packet) return false;
    const Whole count = (*packet & COUNT) + 1;
    at += 1 + ((*packet & SAME) != 0 ? 1 : count) * deep;
    if (count > pixels || at > rest.bytes.size()) return false;
    pixels -= count;
  }
  return true;
}

}  // namespace

auto PIXELS::CONVERT::HEAD::tga(const Reader &file) -> Head {
  if (file.bytes.size() < ::HEAD) return {};
  const Facts facts = ::facts(file);
  if (!::sound(facts)) return {};
  const Whole pixels = facts.w * facts.h, deep = ::deep(facts.bits);
  const Reader rest = file.from(
    ::HEAD + facts.named +
    facts.mapped * facts.colours * ::deep(facts.coloured));
  const Flag whole = facts.packed ? ::unpacked(rest, pixels, deep)
                                  : rest.bytes.size() >= pixels * deep;
  return whole ? Head{TGA, facts.w, facts.h} : Head{};
}
