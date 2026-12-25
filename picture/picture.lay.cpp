// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <bit>
#include <utility>

#include "picture.lay.solid.hpp"
#include "picture.tiles.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Whole OPAQUE = PALETTE::WHOLE;

auto rounded(Whole value, Whole by) -> Channel {
  return Channel((value + by / 2) / by);
}

auto erased(Colour top, Colour under) -> Colour {
  under.alpha =
    ::rounded(Whole(under.alpha) * (::OPAQUE - top.alpha), ::OPAQUE);
  return under.alpha == 0 ? Colour{} : under;
}

void laid(
  const Colour *top, Colour *under, Row chosen, Flag erase, Flag &changed) {
  for (Row left = chosen; left != 0; left &= left - 1) {
    const Whole x = Whole(std::countr_zero(left));
    if (top[x].alpha == 0) continue;
    const Colour whole =
      erase ? ::erased(top[x], under[x]) : over(top[x], under[x]);
    changed = changed || whole != under[x];
    under[x] = whole;
  }
}

template <typename Source>
auto laid(const Tile &under, const Rows &rows, Source top, Flag erase) -> Tile {
  auto made =
    under ? std::make_shared<Pixels>(*under) : std::make_shared<Pixels>();
  Flag changed = false;
  for (Whole y = 0; y < SIDE; ++y) {
    if (rows[y] == 0) continue;
    const Colour *from = top(y);
    Colour *to = made->data() + y * SIDE;
    if (erase || !SOLID::laid(from, to, rows[y], changed))
      ::laid(from, to, rows[y], erase, changed);
  }
  if (!changed) return under;
  if (erase) return shared(std::move(made));
  return made;
}

}  // namespace

auto PIXELS::PICTURE::over(Colour top, Colour under) -> Colour {
  if (under.alpha == 0 || top.alpha == ::OPAQUE) return top;
  if (top.alpha == 0) return under;
  const Whole above = top.alpha * ::OPAQUE;
  const Whole below = under.alpha * (::OPAQUE - top.alpha);
  const Whole whole = above + below;
  const auto mixed = [&](Channel one, Channel other) {
    return ::rounded(one * above + other * below, whole);
  };
  return {
    mixed(top.red, under.red), mixed(top.green, under.green),
    mixed(top.blue, under.blue), ::rounded(whole, ::OPAQUE)};
}

auto PIXELS::PICTURE::lay(
  const Tile &under, const Rows &rows, Colour colour, Flag erase) -> Tile {
  std::array<Colour, SIDE> row;
  row.fill(colour);
  return ::laid(under, rows, [&](Whole) { return row.data(); }, erase);
}

auto PIXELS::PICTURE::lay(
  const Tile &under, const Rows &rows, const Tile &colours, Flag erase)
  -> Tile {
  if (!colours) return under;
  return ::laid(
    under, rows, [&](Whole y) { return colours->data() + y * SIDE; }, erase);
}
