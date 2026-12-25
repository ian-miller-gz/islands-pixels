// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "convert.panes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;
namespace PANE = PURE::PANE;

constexpr Float SIDE = 256.0f;
constexpr Float DOWN = 34.0f - RAISED::HEAD, PLACES[] = {8.0f, 272.0f};

struct Shown {
  Whole number = NONE;
  Sides made;
  PANE::Look look;
  auto operator==(const Shown &) const -> Flag = default;
};

struct Panes {
  Whole image = 0;
  Shown before, after;
  PANE::Kept kept[2];
  Whole plate = 0;
};
Panes held;

void renew(
  Whole place, const Shown &now, const Shown &last,
  const PURE::Source *source) {
  if (now == last) return;
  PANE::Kept &kept = ::held.kept[place];
  if (now.number != last.number) kept = {};
  VIEWS::CONVERT::write(::held.plate, place, source, now.made, now.look, kept);
}

auto made() -> Sides {
  const auto *result = MAKER::GET::result();
  return result == nullptr ? numbers().sides
                           : Sides{result->made.full.w, result->made.full.h};
}

auto stood(GUI::Handle page, Whole side) -> VIEWPORT::Stand {
  const auto &[number, from, look] = ::held.before;
  const Sides now = ::made();
  const Whole image = MAKER::GET::image().number;
  const Flag same = ::held.image == image && look.side == side;
  ::held.image = image;
  const VIEWPORT::Stand stand = same
                                  ? PANE::resized(look.stand, from, now, side)
                                  : PANE::settled({}, now, side);
  return image == 0 ? stand : pull(page, stand, now, side);
}

}  // namespace

void PIXELS::VIEWS::CONVERT::panes(GUI::Handle page) {
  const Whole side = Whole(std::lround(ROOM::placed({0, 0, ::SIDE, 0}).w));
  const PANE::Look look = {::stood(page, side), side, dressed(page)};
  const auto *result = MAKER::GET::result();
  const MAKER::Image &image = MAKER::GET::image();
  const Shown before = {image.number, ::made(), look};
  const Shown after = {
    result == nullptr ? 0 : MAKER::GET::results(), before.made, look};
  if (::held.plate == 0) ::held.plate = PLATE::create({2 * side, side});
  ::renew(0, before, ::held.before, image.source.get());
  ::renew(1, after, ::held.after, result == nullptr ? nullptr : &result->made);
  ::held.before = before;
  ::held.after = after;
}

void PIXELS::VIEWS::CONVERT::lay(GFX::Pass &pass, const GFX::Viewport &inside) {
  const Float side = Float(::held.before.look.side), unit = side / ::SIDE;
  for (Whole place = 0; place < std::size(::PLACES); ++place) {
    const SURFACE::Rectangle to = {
      std::round(inside.x + ::PLACES[place] * unit),
      std::round(inside.y + ::DOWN * unit), side, side};
    PLATE::lay(
      ::held.plate, {{Float(place) * side, 0.0f, side, side}, to, to}, pass);
  }
}

void PIXELS::VIEWS::CONVERT::close() {
  PLATE::destroy(::held.plate);
  ::held.plate = 0;
  ::held.before.number = ::held.after.number = NONE;
  for (PANE::Kept &kept : ::held.kept) kept = {};
}

auto PIXELS::VIEWS::CONVERT::GET::stand() -> const VIEWPORT::Stand & {
  return ::held.before.look.stand;
}
