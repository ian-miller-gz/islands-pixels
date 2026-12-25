// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <cstring>

#include "convert.panes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;
namespace PANE = PURE::PANE;

auto coloured(const GFX::Color &colour) -> PICTURE::Colour {
  const auto part = [](Float value) {
    return PICTURE::Channel(std::lround(value * PIXELS::PALETTE::WHOLE));
  };
  return {part(colour.r), part(colour.g), part(colour.b), part(colour.a)};
}

auto drawn(
  const PURE::Source *source, Sides made, const PANE::Look &look,
  PANE::Kept &kept) -> PURE::Raster {
  const auto &[stand, side, dress] = look;
  if (source != nullptr) return PANE::before(*source, made, look, kept);
  return {side, side, Vector<PICTURE::Colour>(side * side, dress.ground)};
}

}  // namespace

auto PIXELS::VIEWS::CONVERT::dressed(GUI::Handle page) -> PANE::Dress {
  const auto &[light, dark] = TEXTURE::GET::greys();
  return {
    ::coloured(GUI::GET::style(page, "surround").color), ::coloured(light),
    ::coloured(dark)};
}

void PIXELS::VIEWS::CONVERT::write(
  Whole plate, Whole place, const PURE::Source *source, Sides made,
  const PANE::Look &look, PANE::Kept &kept) {
  const PURE::Raster pane = ::drawn(source, made, look, kept);
  Vector<Byte> rows(pane.pixels.size() * sizeof(PICTURE::Colour));
  std::memcpy(rows.data(), pane.pixels.data(), rows.size());
  PLATE::write(plate, {Integer(place * pane.w), 0}, {pane.w, pane.h}, rows);
}
