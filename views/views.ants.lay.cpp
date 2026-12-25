// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "views.ants.internal.hpp"
#include "views.face.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using ANTS::Line;
using SURFACE::Look;

constexpr STRING::Hot SHADER = "ants", PAGE = "pixels";
constexpr STRING::Hot DARK = "ants.dark", LIGHT = "ants.light";
constexpr Float RIM = 1.0f;

struct Inks {
  GFX::Color dark, light;
};

struct Block {
  Float left, top, scale, phase;
  Float x, y, w, h;
  Inks inks;
};

auto inks() -> const Inks & {
  static Inks inks;
  static Whole read = NONE;
  const Whole turns = FACE::GET::turns();
  if (std::exchange(read, turns) == turns) return inks;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  inks = {
    GUI::GET::style(page, ::DARK).color, GUI::GET::style(page, ::LIGHT).color};
  return inks;
}

auto cut(const Look &look, const ::Block &block) -> GFX::Viewport {
  const auto &[x, y, w, h] = look.crop;
  const Float west = look.left + block.x * look.scale - ::RIM;
  const Float north = look.top + block.y * look.scale - ::RIM;
  const Float east = west + block.w * look.scale + 3.0f * ::RIM;
  const Float south = north + block.h * look.scale + 3.0f * ::RIM;
  const Float left = std::max(x, west), top = std::max(y, north);
  return {
    left, top, std::min(x + w, east) - left, std::min(y + h, south) - top};
}

void laid(const Line &line, const Look &look, GFX::Pass &pass) {
  const PICTURE::Size size = line.mask->size;
  const ::Block block = {look.left,          look.top,         look.scale,
                         ANTS::GET::phase(), Float(line.at.x), Float(line.at.y),
                         Float(size.w),      Float(size.h),    ::inks()};
  TEXTURE::lay(
    {.shader = ::SHADER, .texture = line.texture, .crop = ::cut(look, block)},
    GFX::pack(block), pass);
}

}  // namespace

void PIXELS::VIEWS::ANTS::lay(Whole, const Look &look, GFX::Pass &pass) {
  const auto found = lines().find(look.document);
  if (found == lines().end()) return;
  for (const Line &line : found->second)
    if (line.shown) ::laid(line, look, pass);
}
