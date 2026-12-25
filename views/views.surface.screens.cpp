// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.surface.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SURFACE::Screen;

void placed(Screen &screen) {
  PICTURE::Size whole = screen.size;
  Whole y = 0;
  for (Whole level = 1; level < SURFACE::LEVELS; ++level) {
    const PICTURE::Size size = COMPOSITE::halved(screen.size, level);
    screen.places[level] = {Integer(screen.size.w), Integer(y)};
    whole.w = std::max(whole.w, screen.size.w + size.w);
    y += size.h;
  }
  whole.h = std::max(whole.h, y);
  screen.texture = TEXTURE::create(whole);
}

auto created(Whole document, PICTURE::Size size) -> Screen {
  static Whole stamps = 0;
  Screen screen;
  screen.document = document;
  screen.stamp = ++stamps;
  screen.size = size;
  screen.laid.size = size;
  screen.tiles.resize(PICTURE::tiles(size));
  ::placed(screen);
  return screen;
}

void thinned(Vector<Screen> &screens) {
  while (screens.size() >= SURFACE::KEPT) {
    const auto oldest = std::ranges::min_element(screens, {}, &Screen::seen);
    TEXTURE::retire(oldest->texture);
    screens.erase(oldest);
  }
}

}  // namespace

auto PIXELS::VIEWS::SURFACE::screens() -> Vector<Screen> & {
  static Vector<Screen> kept;
  return kept;
}

auto PIXELS::VIEWS::SURFACE::screen(Whole document, PICTURE::Size size)
  -> Screen & {
  Vector<Screen> &kept = screens();
  const auto held = std::ranges::find(kept, document, &Screen::document);
  if (held != kept.end()) {
    if (held->size == size) return *held;
    drop(document);
  }
  ::thinned(kept);
  kept.push_back(::created(document, size));
  return kept.back();
}

auto PIXELS::VIEWS::SURFACE::found(Whole stamp) -> Screen * {
  const auto held = std::ranges::find(screens(), stamp, &Screen::stamp);
  return held == screens().end() ? nullptr : &*held;
}

void PIXELS::VIEWS::SURFACE::drop(Whole document) {
  std::erase_if(screens(), [&](const Screen &screen) {
    if (screen.document != document) return false;
    TEXTURE::retire(screen.texture);
    return true;
  });
}

auto PIXELS::VIEWS::SURFACE::GET::waiting(Whole document) -> Whole {
  const auto held = std::ranges::find(screens(), document, &Screen::document);
  if (held == screens().end()) return 0;
  const Flag whole = pace(document).live == 0;
  return Whole(std::ranges::count_if(held->tiles, [&](const State &state) {
    return owed(state, {}) && !(whole && state.rough);
  }));
}
