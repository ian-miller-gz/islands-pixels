// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LAYERS::Press;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SELECTING = "note.selecting", UNDRAWN = "note.undrawn";
constexpr Whole SHARE = 64;

struct Drawn {
  PICTURE::Tiles tiles;
  PICTURE::Mask mask;
  Whole next = 0;
};

auto turned(Drawn &drawn) -> Flag {
  const Whole all = PICTURE::tiles(drawn.tiles.size);
  for (Whole left = ::SHARE; left > 0 && drawn.next < all; ++drawn.next)
    if (const PICTURE::Tile &held = PICTURE::at(drawn.tiles, drawn.next)) {
      PICTURE::put(drawn.mask, drawn.next, PICTURE::drawn(held));
      --left;
    }
  return drawn.next == all;
}

void landed(Whole document, const Drawn &drawn) {
  SELECTION::take(document, drawn.mask, TOOLS::SELECT::NEW);
}

void selected(Whole document, Whole layer) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const PICTURE::Tiles &tiles = PICTURE::layer(picture, layer).tiles;
  if (!tiles.table) return FOOT::note(FOOT::TOLD, ::UNDRAWN);
  const auto drawn =
    std::make_shared<Drawn>(tiles, PICTURE::Mask{tiles.size, {}});
  static_cast<void>(MAKING::begin(
    document, {.note = ::SELECTING,
               .turn = [drawn] { return ::turned(*drawn); },
               .land = [drawn, document] { ::landed(document, *drawn); }}));
}

auto wants(const Press &press) -> Flag {
  return press.cell == LAYERS::THUMB && press.control && press.closed &&
         !press.travelled;
}

void turned(const Press &press) {
  const Whole document = press.document, layer = press.layer;
  static_cast<void>(
    LAYERS::act(document, [document, layer] { ::selected(document, layer); }));
}

const Flag filed =
  LAYERS::offer({.name = "pixels", .wants = ::wants, .turn = ::turned});

}  // namespace
