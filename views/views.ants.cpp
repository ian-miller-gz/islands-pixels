// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.ants.internal.hpp"

#include <cmath>

#include "../disk.hpp"
#include "../session.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using ANTS::Line;
using ANTS::lines;

constexpr STRING::Hot NAME = "ants";
constexpr Float STEPS = 8.0f;
constexpr Float STRIPES = 8.0f;

Whole carried = 0;
Flag moves = true;
Float stopped = 0.0f;

void closed(Whole document) {
  const auto found = lines().extract(document);
  if (found.empty()) return;
  for (const Line &line : found.mapped()) TEXTURE::retire(line.texture);
}

const Flag filed =
  SURFACE::offer({.name = ::NAME, .lay = ANTS::lay}) &&
  SESSION::DOCUMENTS::offer({.name = ::NAME, .closed = ::closed});

}  // namespace

auto PIXELS::VIEWS::ANTS::lines() -> Map<Whole, std::array<Line, SLOTS>> & {
  static Map<Whole, std::array<Line, SLOTS>> rows;
  return rows;
}

void PIXELS::VIEWS::ANTS::show(
  Whole document, Slot slot, const PICTURE::Selection &mask) {
  if (!mask) return hide(document, slot);
  Line &line = lines()[document][slot];
  if (line.mask != mask) ::carried += carry(line, mask);
  line.shown = line.texture != GFX::NONE;
}

void PIXELS::VIEWS::ANTS::shift(Whole document, Slot slot, PICTURE::Cell at) {
  lines()[document][slot].at = at;
}

void PIXELS::VIEWS::ANTS::hide(Whole document, Slot slot) {
  const auto found = lines().find(document);
  if (found != lines().end()) found->second[slot].shown = false;
}

void PIXELS::VIEWS::ANTS::moving(Flag moves) {
  ::stopped = GET::phase();
  ::moves = moves;
}

void PIXELS::VIEWS::ANTS::close() { lines().clear(); }

auto PIXELS::VIEWS::ANTS::GET::shown(Whole document, Slot slot) -> Flag {
  const auto found = lines().find(document);
  return found != lines().end() && found->second[slot].shown;
}

auto PIXELS::VIEWS::ANTS::GET::moving() -> Flag { return ::moves; }

auto PIXELS::VIEWS::ANTS::GET::phase() -> Float {
  if (!::moves) return ::stopped;
  const Float gone = std::floor(DISK::GET::clock() * ::STEPS);
  return gone - ::STRIPES * std::floor(gone / ::STRIPES);
}

auto PIXELS::VIEWS::ANTS::GET::uploads() -> Whole { return ::carried; }
