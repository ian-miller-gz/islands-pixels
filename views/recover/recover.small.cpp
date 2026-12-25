// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <cmath>

#include "recover.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::RECOVER::Entry;
using SURFACE::Rectangle;
namespace KEPT = SESSION::RECOVER;

constexpr Whole SIDE = KEPT::SIDE, BYTES = 4;
constexpr Float WEST = 12.0f, NORTH = 36.0f - RAISED::HEAD;
constexpr Float WIDE = 40.0f, SQUARE = 5.0f;

struct Store {
  Whole plate = 0, shown = 0;
  std::array<String, RECOVER::MOST> files;
};
Store store;

void written(Whole place, const Entry &one) {
  const String file = one.small.empty() ? String() : one.file;
  if (::store.files[place] == file) return;
  ::store.files[place] = file;
  PLATE::write(
    ::store.plate, {0, Integer(place * ::SIDE)}, {::SIDE, ::SIDE},
    file.empty() ? Vector<Byte>(::SIDE * ::SIDE * ::BYTES) : one.small);
}

}  // namespace

void PIXELS::VIEWS::RECOVER::draw(GUI::Handle page) {
  if (::store.plate == 0)
    ::store.plate = PLATE::create({::SIDE, MOST * ::SIDE});
  const Vector<Whole> rows = GET::rows();
  const Whole first = GUI::GET::first(page, ROWS);
  ::store.shown = 0;
  for (Whole row = first; row < rows.size() && ::store.shown < MOST; ++row) {
    KEPT::draw(rows[row]);
    ::written(::store.shown++, KEPT::GET::entries()[rows[row]]);
  }
}

void PIXELS::VIEWS::RECOVER::lay(GFX::Pass &pass, const GFX::Viewport &inside) {
  const Float unit = ROOM::placed({0.0f, 0.0f, 1.0f, 1.0f}).w;
  const Float side = std::round(::WIDE * unit);
  for (Whole place = 0; place < ::store.shown; ++place) {
    const Float down = ::NORTH + Float(place) * PITCH;
    const Rectangle to = {
      std::round(inside.x + ::WEST * unit), std::round(inside.y + down * unit),
      side, side};
    const Rectangle from = {
      0.0f, Float(place * ::SIDE), Float(::SIDE), Float(::SIDE)};
    PLATE::lay(
      ::store.plate,
      {.from = from,
       .to = to,
       .crop = to,
       .square = std::round(::SQUARE * unit),
       .smooth = true},
      pass);
  }
}
