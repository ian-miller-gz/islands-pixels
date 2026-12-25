// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.surface.fade.hpp"
#include "views.surface.fade.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SURFACE::Screen;
using SURFACE::FADE::Sheet;

struct Near {
  Whole document = 0, layer = 0, frame = 0;
};
Near near;
Whole stamps = 0;

auto asked(const Screen &screen) -> Whole {
  if (
    ::near.document != screen.document ||
    ::near.frame != TEXTURE::GET::frame() ||
    PICTURE::place(screen.laid, ::near.layer) == NONE)
    return 0;
  const PICTURE::Layer &layer = PICTURE::layer(screen.laid, ::near.layer);
  return layer.facts.shown ? layer.number : 0;
}

auto fits(
  const Sheet &sheet, const Screen &screen, const Vector<Whole> &view,
  Whole level) -> Flag {
  return sheet.stamp != 0 && sheet.document == screen.document &&
         sheet.level == level && std::ranges::includes(sheet.tiles, view) &&
         COMPOSITE::FADE::alike(sheet.picture, screen.laid, sheet.layer);
}

void begun(
  Sheet &sheet, const Screen &screen, const Vector<Whole> &view, Whole level) {
  sheet.stamp = ++::stamps;
  sheet.document = screen.document;
  sheet.layer = ::near.layer;
  sheet.level = level;
  sheet.picture = screen.laid;
  sheet.tiles = view;
  sheet.knots = COMPOSITE::FADE::knots(screen.laid, sheet.layer);
  const PICTURE::Size whole = SURFACE::FADE::extent(sheet);
  if (sheet.texture != GFX::NONE && sheet.whole == whole) return;
  TEXTURE::retire(sheet.texture);
  sheet.texture = TEXTURE::create(whole);
  sheet.whole = whole;
}

}  // namespace

void PIXELS::VIEWS::SURFACE::fade(Whole document, Whole layer) {
  ::near = {document, layer, TEXTURE::GET::frame()};
}

auto PIXELS::VIEWS::SURFACE::FADE::sheets() -> Map<Whole, Sheet> & {
  static Map<Whole, Sheet> sheets;
  return sheets;
}

auto PIXELS::VIEWS::SURFACE::FADE::turn(
  Whole region, const Screen &screen, const Vector<Whole> &view, Whole level)
  -> Stand {
  Sheet &sheet = sheets()[region];
  const Whole layer = ::asked(screen);
  const Flag held =
    ::fits(sheet, screen, view, level) && (layer == 0 || layer == sheet.layer);
  if (!held && sheet.stamp != 0) leave(sheet);
  if (!held && (layer == 0 || view.empty())) return NONE;
  if (!held) ::begun(sheet, screen, view, level);
  if (sheet.texture == GFX::NONE) return NONE;
  make(sheet);
  carry(sheet);
  return ready(sheet) ? READY : MAKING;
}

void PIXELS::VIEWS::SURFACE::FADE::drop(Whole document) {
  for (auto &[region, sheet] : sheets()) {
    if (sheet.document != document) continue;
    leave(sheet);
    TEXTURE::retire(std::exchange(sheet.texture, GFX::NONE));
  }
}
