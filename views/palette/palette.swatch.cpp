// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../text.hpp"
#include "palette.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace SWATCHES = PIXELS::PALETTE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot FULL = "note.full", COLOURLESS = "note.colourless";

}  // namespace

void PIXELS::VIEWS::PALETTE::add(Whole document) {
  const SWATCHES::Palette &palette = DOCUMENTS::GET::picture(document).palette;
  if (const Whole aimed = GET::aimed(document); aimed != NONE)
    return reveal(document, aimed);
  if (palette.swatches.size() >= SWATCHES::MOST)
    return FOOT::note(FOOT::TOLD, ::FULL);
  const Whole gap = GET::gap(document);
  const auto swatch = SWATCHES::swatch(SESSION::COLOURS::GET::first());
  if (take(document, SWATCHES::added(palette, swatch, gap))) aim(document, gap);
}

void PIXELS::VIEWS::PALETTE::remove(Whole document) {
  const Whole aimed = GET::aimed(document);
  const SWATCHES::Palette &palette = DOCUMENTS::GET::picture(document).palette;
  if (aimed == NONE || !take(document, SWATCHES::removed(palette, aimed)))
    return;
  if (const Whole left = palette.swatches.size(); left > 0)
    choose(document, std::min(aimed, left - 1));
}

void PIXELS::VIEWS::PALETTE::paste(Whole document, const String &text) {
  if (!DOCUMENTS::GET::stands(document)) return;
  const auto read = SWATCHES::HEX::read(text);
  if (read.swatches.empty()) return FOOT::note(FOOT::TOLD, ::COLOURLESS);
  const SWATCHES::Palette &palette = DOCUMENTS::GET::picture(document).palette;
  static_cast<void>(take(
    document, SWATCHES::joined(palette, read.swatches, GET::gap(document))));
  const Flag over = std::ranges::any_of(read.swatches, [&](const auto &one) {
    return SWATCHES::found(palette, SWATCHES::colour(one), 0) == NONE;
  });
  if (over) FOOT::note(FOOT::TOLD, ::FULL);
}
