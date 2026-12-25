// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.draft.hpp"

#include <utility>

using namespace PIXELS::PICTURE;

namespace {
using namespace PIXELS;
using TOOLS::DRAFT::Draft;

auto opaque(Colour colour) -> Flag { return colour.alpha == PALETTE::WHOLE; }

auto laid(const TOOLS::Ink &ink) -> Tile {
  if (!ink.both) return tile(ink.first);
  Pixels pixels;
  for (Whole at = 0; at < pixels.size(); ++at)
    pixels[at] =
      (ink.pattern[at / SIDE] >> at % SIDE & 1) != 0 ? ink.first : ink.second;
  return tile(pixels);
}

auto solid(const TOOLS::Ink &ink) -> Flag {
  if (const auto &colours = ink.ramp.colours; !colours.empty())
    return ::opaque(colours.front()) && ::opaque(colours.back());
  return !ink.erase && ::opaque(ink.first) &&
         (!ink.both || ::opaque(ink.second));
}

void awaited(Draft &draft, Whole tile) {
  if (draft.awaited[tile]) return;
  draft.awaited[tile] = true;
  draft.stale.push_back(tile);
}

void cut(Rows &rows, const Rows &by) {
  for (Whole y = 0; y < SIDE; ++y) rows[y] &= by[y];
}

}  // namespace

auto PIXELS::TOOLS::DRAFT::begin(const Picture &picture, const Ink &ink)
  -> Draft {
  return {
    .before = picture,
    .drawn = picture,
    .ink = ink,
    .laid = ::laid(ink),
    .solid = ::solid(ink),
    .mask = {picture.size, {}},
    .stale = {},
    .awaited = Vector<Flag>(tiles(picture.size))};
}

void PIXELS::TOOLS::DRAFT::cover(
  Draft &draft, const Mask &mask, const Vector<Whole> &touched) {
  const Selection &selection = draft.before.selection;
  for (const Whole tile : touched) {
    Rows wanted = rows(mask, tile);
    if (selection) ::cut(wanted, rows(*selection, tile));
    if (!draft.ink.both) ::cut(wanted, draft.ink.pattern);
    if (wanted == rows(draft.mask, tile)) continue;
    put(draft.mask, tile, wanted);
    ::awaited(draft, tile);
  }
}

void PIXELS::TOOLS::DRAFT::grade(Draft &draft, const GRADIENT::Ramp &ramp) {
  draft.ink.ramp = ramp;
  draft.solid = ::solid(draft.ink);
  for (const auto &[tile, rows] : draft.mask.tiles) ::awaited(draft, tile);
}

auto PIXELS::TOOLS::DRAFT::owed(const Draft &draft) -> Whole {
  return draft.stale.size();
}

auto PIXELS::TOOLS::DRAFT::done(Draft &draft) -> Edit {
  return edit(LAID, draft.before, std::move(draft.drawn));
}
