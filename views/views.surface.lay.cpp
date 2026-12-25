// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <string_view>
#include <tuple>

#include "views.surface.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SURFACE::Look;
using SURFACE::Over;

auto overs() -> Vector<Over> & {
  static Vector<Over> rows;
  return rows;
}

auto before(const Over &one, const Over &other) -> Flag {
  return std::tuple(one.rank, std::string_view(one.name)) <
         std::tuple(other.rank, std::string_view(other.name));
}

auto viewed(const Look &look, PICTURE::Size size) -> Vector<Whole> {
  const auto &[x, y, w, h] = look.crop;
  const auto low = [&](Float at, Float corner) {
    return Integer(std::floor((at - corner) / look.scale));
  };
  const auto high = [&](Float at, Float corner) {
    return Integer(std::ceil((at - corner) / look.scale));
  };
  return PICTURE::met(
    size, {{low(x, look.left), low(y, look.top)},
           {high(x + w, look.left), high(y + h, look.top)}});
}

}  // namespace

auto PIXELS::VIEWS::SURFACE::offer(const Over &over) -> Flag {
  Vector<Over> &rows = ::overs();
  rows.insert(std::ranges::upper_bound(rows, over, ::before), over);
  return true;
}

void PIXELS::VIEWS::SURFACE::lay(
  Whole region, const Look &look, GFX::Pass &pass) {
  const PICTURE::Picture &shown = GET::shown(look.document);
  if (shown.size.w == 0 || look.crop.w <= 0.0f || look.crop.h <= 0.0f) return;
  Screen &kept = screen(look.document, shown.size);
  kept.seen = TEXTURE::GET::frame();
  const Whole level = std::min(look.halves, LEVELS - 1);
  compare(kept, shown, pace(look.document), level);
  draw(sourced(region, kept, ::viewed(look, shown.size), level), look, pass);
  if (look.bare) return;
  for (const Over &over : ::overs()) over.lay(region, look, pass);
}
