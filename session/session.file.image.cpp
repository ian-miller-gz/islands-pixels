// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstring>
#include <island/graphics/images/images.hpp>
#include <utility>

#include "../export.hpp"
#include "session.file.decoded.hpp"
#include "session.file.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::FILING;
using CONVERT::Raster;
namespace HEAD = CONVERT::HEAD;

auto refused(const HEAD::Head &head) -> Answer {
  if (head.form == HEAD::NEITHER) return ALIEN;
  return head.w > PICTURE::MOST || head.h > PICTURE::MOST ? LARGE : DONE;
}

}  // namespace

auto PIXELS::SESSION::FILING::decoded(const Vector<Byte> &bytes) -> Raster {
  const GFX::IMAGES::Image image =
    GFX::IMAGES::decode(bytes.data(), bytes.size());
  Raster raster{image.width, image.height, {}};
  raster.pixels.resize(raster.w * raster.h);
  if (!raster.pixels.empty())
    std::memcpy(
      static_cast<void *>(raster.pixels.data()), image.rgba.data(),
      raster.pixels.size() * sizeof(PICTURE::Colour));
  return raster;
}

auto PIXELS::SESSION::FILING::coloured(const Raster &raster, const String &name)
  -> PALETTE::Palette {
  Vector<PICTURE::Colour> colours;
  for (Whole y = 0; y < raster.h; ++y) {
    const PICTURE::Colour *from = raster.pixels.data() + y * raster.w;
    Vector<PICTURE::Colour> row(from, from + raster.w);
    std::erase_if(
      row, [](const PICTURE::Colour &one) { return one.alpha == 0; });
    for (PICTURE::Colour &one : row) one.alpha = PALETTE::WHOLE;
    if (!EXPORT::counted(colours, row)) return {};
  }
  if (colours.empty()) return {};
  PALETTE::Palette palette{PALETTE::NAMES::clean(name), {}};
  for (const auto &[red, green, blue, alpha] : colours)
    palette.swatches.push_back({red, green, blue, {}});
  return palette;
}

void PIXELS::SESSION::FILING::image(Opening &opening) {
  opening.image = true;
  Vector<Byte> bytes;
  const DISK::Answer read = DISK::read(opening.path, bytes, LARGEST);
  opening.answer = read == DISK::LARGE ? ALIEN : answered(read);
  if (read != DISK::DONE) return;
  const HEAD::Head head = HEAD::read(bytes);
  opening.answer = ::refused(head);
  if (opening.answer != DONE) return;
  const Raster raster = CONVERT::turned(decoded(bytes), head.turn);
  if (raster.pixels.empty()) return void(opening.answer = DAMAGED);
  opening.picture = CONVERT::picture(raster, coloured(raster, opening.name));
}
