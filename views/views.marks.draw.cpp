// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/sprites/sprites.hpp>
#include <island/gui/gui.hpp>

#include "views.marks.hpp"

namespace {
using namespace PIXELS;
using VIEWS::MARKS::Picture;
namespace ATLASES = GFX::SPRITES::ATLASES;

auto filed() -> Vector<Picture> & {
  static Vector<Picture> rows;
  return rows;
}

auto drawn(const Picture &picture) -> Vector<Byte> {
  Vector<Byte> pixels;
  for (Whole y = 0; y < picture.h; ++y)
    for (Whole x = 0; x < picture.w; ++x) {
      const auto [red, green, blue, alpha] = picture.texel(x, y);
      pixels.insert(
        pixels.end(), {Byte(red), Byte(green), Byte(blue), Byte(alpha)});
    }
  return pixels;
}

}  // namespace

auto PIXELS::VIEWS::MARKS::offer(const Picture &picture) -> Flag {
  ::filed().push_back(picture);
  return true;
}

void PIXELS::VIEWS::MARKS::draw() {
  for (const Picture &picture : ::filed()) {
    const auto &[name, w, h, texel] = picture;
    GUI::bind(name, ATLASES::create(w, h, {w, h}, ::drawn(picture)));
  }
}
