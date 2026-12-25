// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <optional>
#include <string_view>

#include <island/graphics/sprites/sprites.hpp>
#include <island/gui/gui.hpp>
#include <logger.hpp>

#include "views.marks.hpp"

namespace {
using namespace PIXELS;
using VIEWS::MARKS::Mark;
namespace ATLASES = GFX::SPRITES::ATLASES;

constexpr STRING::Hot PREFIX = "mark.", CHECKER = "checker";
constexpr STRING::Hot CATEGORY = "~/pixels/marks";
constexpr Whole SIDE = 16, SQUARE = 4;
constexpr Char FIRST = '1', LAST = '9';
constexpr Whole WHOLE = 0xff, TENTHS = 10;
constexpr Byte WHITE = Byte(0xff), GREY = Byte(0xcc);

struct Tone {
  Char sign = '.';
  Byte alpha = 0;
};
constexpr Tone TONES[] = {{'#', Byte(0xff)}, {'x', Byte(0x80)}, {'.', 0}};

auto filed() -> Vector<Mark> & {
  static Vector<Mark> rows;
  return rows;
}

void put(Vector<Byte> &pixels, Byte grey, Byte alpha) {
  pixels.insert(pixels.end(), {grey, grey, grey, alpha});
}

auto toned(Char sign) -> std::optional<Byte> {
  if (sign >= ::FIRST && sign <= ::LAST)
    return Byte((sign - ::FIRST + 1) * ::WHOLE / ::TENTHS);
  const auto *at = std::ranges::find(::TONES, sign, &Tone::sign);
  if (at == std::end(::TONES)) return std::nullopt;
  return at->alpha;
}

auto drawn(std::string_view art) -> Vector<Byte> {
  Vector<Byte> pixels;
  for (const Char sign : art)
    if (const auto alpha = ::toned(sign)) ::put(pixels, ::WHITE, *alpha);
  return pixels;
}

auto checkered() -> Vector<Byte> {
  Vector<Byte> pixels;
  for (Whole at = 0; at < ::SIDE * ::SIDE; ++at) {
    const Whole across = at % ::SIDE / ::SQUARE, down = at / ::SIDE / ::SQUARE;
    ::put(pixels, (across + down) % 2 == 0 ? ::WHITE : ::GREY, ::WHITE);
  }
  return pixels;
}

void bound(const String &name, const Vector<Byte> &pixels) {
  if (pixels.size() != ::checkered().size())
    return LOGGER::get(::CATEGORY).error("mark refused " + name);
  const ATLASES::Cell cell = {::SIDE, ::SIDE};
  GUI::bind(name.c_str(), ATLASES::create(::SIDE, ::SIDE, cell, pixels));
}

}  // namespace

auto PIXELS::VIEWS::MARKS::offer(const Mark &mark) -> Flag {
  ::filed().push_back(mark);
  return true;
}

void PIXELS::VIEWS::MARKS::bind() {
  for (const Mark &mark : ::filed())
    ::bound(::PREFIX + String(mark.name), ::drawn(mark.art));
  ::bound(::CHECKER, ::checkered());
  draw();
}
