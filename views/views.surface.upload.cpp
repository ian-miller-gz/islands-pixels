// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.surface.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SURFACE::Made;
using SURFACE::Screen;

Whole laid = 0, carried = 0, last = 0;

auto stale(Screen &screen, const Vector<Made> &rows, Whole level, Whole version)
  -> Vector<const Made *> {
  Vector<const Made *> older;
  for (const Made &made : rows) {
    Whole &written = screen.tiles[made.tile].written[level];
    if (written < version) older.push_back(&made);
    written = std::max(written, version);
  }
  return older;
}

}  // namespace

auto PIXELS::VIEWS::SURFACE::write(
  Screen &screen, const Vector<Made> &rows, const Span &span, Whole version)
  -> Whole {
  if (screen.texture == GFX::NONE) return 0;
  Whole most = 0;
  for (Whole level = span.from; level < span.from + span.count; ++level) {
    const Vector<const Made *> older = ::stale(screen, rows, level, version);
    carry({screen.texture, screen.size, screen.places[level], level}, older);
    most = std::max(most, older.size());
  }
  if (most > 0) ::last = TEXTURE::GET::frame();
  return most;
}

void PIXELS::VIEWS::SURFACE::count(Whole tiles, Whole uploads) {
  ::laid += tiles;
  ::carried += uploads;
}

auto PIXELS::VIEWS::SURFACE::GET::lays() -> Whole { return ::laid; }

auto PIXELS::VIEWS::SURFACE::GET::uploads() -> Whole { return ::carried; }

auto PIXELS::VIEWS::SURFACE::GET::last() -> Whole { return ::last; }
