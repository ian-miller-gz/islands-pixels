// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>

#include "views.surface.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot SHADER = "canvas";
constexpr Float CHECKERED = 1.0f, PIXELLED = 2.0f, CELLED = 4.0f;

struct Block {
  Float left, top, scale, square;
  SURFACE::Rectangle checker;
  Float w, h, level, flags;
  Float x, y, other[2];
  std::array<Float, 4> grid;
  Float faint, strong, part, spare;
  GFX::Color light, dark;
};

auto flags(const SURFACE::Look &look) -> Float {
  return (look.checkered ? ::CHECKERED : 0.0f) +
         (look.grid.pixels ? ::PIXELLED : 0.0f) +
         (look.grid.cells ? ::CELLED : 0.0f);
}

auto checker(const SURFACE::Look &look, PICTURE::Size size)
  -> SURFACE::Rectangle {
  if (look.checker.w > 0.0f && look.checker.h > 0.0f) return look.checker;
  return {
    look.left, look.top, Float(size.w) * look.scale,
    Float(size.h) * look.scale};
}

auto placed(const SURFACE::Source &source, const SURFACE::Look &look) -> Block {
  const auto &[seat, other, part] = source;
  Block block{};
  block.left = look.left;
  block.top = look.top;
  block.scale = look.scale;
  block.square = std::max(look.square, 1.0f);
  block.checker = ::checker(look, seat.size);
  block.w = Float(seat.size.w);
  block.h = Float(seat.size.h);
  block.level = Float(seat.level);
  block.flags = ::flags(look);
  block.x = Float(seat.at.x);
  block.y = Float(seat.at.y);
  block.other[0] = Float(other.x);
  block.other[1] = Float(other.y);
  block.part = part;
  return block;
}

}  // namespace

auto PIXELS::VIEWS::SURFACE::source(const Screen &screen, Whole level)
  -> Source {
  return {{screen.texture, screen.size, screen.places[level], level}, {}};
}

void PIXELS::VIEWS::SURFACE::draw(
  const Source &source, const Look &look, GFX::Pass &pass) {
  const auto &[light, dark] = TEXTURE::GET::greys();
  const auto &[x, y, w, h] = look.crop;
  ::Block block = ::placed(source, look);
  block.grid = {look.grid.w, look.grid.h, look.grid.x, look.grid.y};
  block.faint = look.grid.faint;
  block.strong = look.grid.strong;
  block.light = light;
  block.dark = dark;
  TEXTURE::lay(
    {.shader = ::SHADER, .texture = source.seat.texture, .crop = {x, y, w, h}},
    GFX::pack(block), pass);
}
