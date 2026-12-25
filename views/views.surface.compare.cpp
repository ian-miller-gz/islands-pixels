// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.surface.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SURFACE::Made;
using SURFACE::Screen;
using SURFACE::State;

constexpr Whole LARGE = 256;

void settled(Screen &screen) {
  for (State &state : screen.tiles)
    if (std::exchange(state.rough, false)) state.changed = screen.version;
}

}  // namespace

auto PIXELS::VIEWS::SURFACE::owed(const State &state, const Span &span)
  -> Flag {
  const auto from = state.written.begin() + std::ptrdiff_t(span.from);
  return std::any_of(
    from, from + std::ptrdiff_t(span.count),
    [&](Whole version) { return version < state.changed; });
}

auto PIXELS::VIEWS::SURFACE::hurry(
  Screen &screen, const Vector<Whole> &tiles, const Span &span) -> Whole {
  Vector<Made> rows;
  for (const Whole tile : tiles) {
    const PICTURE::Tile laid = COMPOSITE::quick(screen.flat, screen.laid, tile);
    rows.push_back(made(screen.size, tile, laid, span));
    screen.tiles[tile].rough = true;
  }
  return write(screen, rows, span, screen.version);
}

void PIXELS::VIEWS::SURFACE::compare(
  Screen &screen, const PICTURE::Picture &picture, const Pace &pace,
  Whole level) {
  const COMPOSITE::Change change = COMPOSITE::changed(screen.laid, picture);
  const Flag rough =
    !pace.trial && std::ranges::any_of(screen.tiles, &State::rough);
  screen.laid = picture;
  if (change.tiles.empty() && !rough) return;
  ++screen.version;
  for (const Whole tile : change.tiles) {
    screen.tiles[tile].changed = screen.version;
    screen.tiles[tile].rough = false;
  }
  if (rough) ::settled(screen);
  const Flag whole = pace.trial && pace.live == 0;
  if (whole && change.aimed && change.tiles.size() <= ::LARGE)
    count(change.tiles.size(), hurry(screen, change.tiles, {level, 1}));
}
