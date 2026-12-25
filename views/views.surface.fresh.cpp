// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.surface.worker.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SURFACE::Screen;
using SURFACE::Span;
using SURFACE::State;

struct Spent {
  Whole frame = 0, tiles = 0;
};
Spent shared, hurried;

auto afforded(Spent &spent, Whole cost, Whole most) -> Flag {
  const Whole now = TEXTURE::GET::frame();
  if (std::exchange(spent.frame, now) != now) spent.tiles = 0;
  if (spent.tiles + cost > most) return false;
  spent.tiles += cost;
  return true;
}

auto lacking(
  const Screen &screen, const Vector<Whole> &view, const Span &span,
  Flag rough = false) -> Vector<Whole> {
  Vector<Whole> tiles;
  for (const Whole tile : view)
    if (const State &state = screen.tiles[tile];
        owed(state, span) && (state.rough || !rough))
      tiles.push_back(tile);
  return tiles;
}

}  // namespace

auto PIXELS::VIEWS::SURFACE::freshen(
  Screen &screen, const Vector<Whole> &view, Whole level) -> Flag {
  const Span span{level, 1};
  const Whole live = pace(screen.document).live;
  if (live == 0) hurry(screen, ::lacking(screen, view, span, true), span);
  Vector<Whole> late = ::lacking(screen, view, span);
  if (late.empty()) return true;
  if (live != 0 && ::afforded(::hurried, late.size(), live)) {
    count(late.size(), hurry(screen, late, span));
    return true;
  }
  const Whole cost = late.size() * screen.laid.layers.size();
  if (live == 0 && ::afforded(::shared, cost, SHARE)) {
    Vector<Made> rows;
    for (const Whole tile : late)
      rows.push_back(
        made(screen.size, tile, COMPOSITE::tile(screen.laid, tile), {}));
    count(rows.size(), write(screen, rows, {}, screen.version));
    return true;
  }
  ask(screen, std::move(late), level);
  return SURFACE::laid(screen, view, level);
}

auto PIXELS::VIEWS::SURFACE::fresh(
  const Screen &screen, const Vector<Whole> &view, Whole level) -> Flag {
  return ::lacking(screen, view, {level, 1}).empty();
}

auto PIXELS::VIEWS::SURFACE::laid(
  const Screen &screen, const Vector<Whole> &view, Whole level) -> Flag {
  return std::ranges::all_of(
    view, [&](Whole tile) { return screen.tiles[tile].written[level] > 0; });
}
