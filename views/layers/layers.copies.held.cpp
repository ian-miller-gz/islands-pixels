// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.copies.hpp"

namespace {
constexpr STRING::Hot UNDRAWN = "note.undrawn";
}  // namespace

void PIXELS::VIEWS::LAYERS::copy(Whole document) {
  static_cast<void>(act(document, [document] {
    const PICTURE::Picture &picture =
      SESSION::DOCUMENTS::GET::picture(document);
    const PICTURE::Layer &aimed = PICTURE::layer(picture, picture.aimed);
    if (!aimed.tiles.table) return FOOT::note(FOOT::TOLD, ::UNDRAWN);
    SESSION::CLIPBOARD::keep(TOOLS::CLIP::taken(aimed));
  }));
}
