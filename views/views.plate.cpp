// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/graphics/backend/resources.hpp>

#include "views.plate.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot SHADER = "plate";
constexpr Whole BYTES = GFX::TEXTURES::STRIDE;

struct Plate {
  PICTURE::Size size;
  GFX::Handle texture = GFX::NONE;
};

Map<Whole, Plate> plates;
Whole made = 0;

struct Block {
  SURFACE::Rectangle from, to;
  Float strength, square, smooth, spare;
  GFX::Color light, dark;
};

auto within(Whole from, Whole wide, Whole side) -> Flag {
  return wide > 0 && from <= side && wide <= side - from;
}

auto shared(const SURFACE::Rectangle &to, const SURFACE::Rectangle &crop)
  -> GFX::Viewport {
  const Float x = std::max(to.x, crop.x), y = std::max(to.y, crop.y);
  return {
    x, y, std::min(to.x + to.w, crop.x + crop.w) - x,
    std::min(to.y + to.h, crop.y + crop.h) - y};
}

}  // namespace

auto PIXELS::VIEWS::PLATE::create(PICTURE::Size size) -> Whole {
  if (
    !::within(0, size.w, PICTURE::MOST) || !::within(0, size.h, PICTURE::MOST))
    return 0;
  const GFX::Handle texture = TEXTURE::create(size);
  if (texture == GFX::NONE) return 0;
  ::plates.emplace(++::made, Plate{size, texture});
  write(::made, {0, 0}, size, Vector<Byte>(size.w * size.h * ::BYTES));
  return ::made;
}

void PIXELS::VIEWS::PLATE::write(
  Whole plate, PICTURE::Cell at, PICTURE::Size size, const Vector<Byte> &rows) {
  const auto held = ::plates.find(plate);
  if (held == ::plates.end() || at.x < 0 || at.y < 0) return;
  const auto &[whole, texture] = held->second;
  const Whole x = Whole(at.x), y = Whole(at.y);
  if (
    !::within(x, size.w, whole.w) || !::within(y, size.h, whole.h) ||
    rows.size() != size.w * size.h * ::BYTES)
    return;
  GFX::TEXTURES::write(texture, rows.data(), x, y, size.w, size.h);
}

void PIXELS::VIEWS::PLATE::lay(
  Whole plate, const Placed &placed, GFX::Pass &pass) {
  const auto held = ::plates.find(plate);
  if (held == ::plates.end()) return;
  const auto &[light, dark] = TEXTURE::GET::greys();
  const ::Block block = {
    placed.from,
    placed.to,
    placed.strength,
    placed.square,
    placed.smooth ? 1.0f : 0.0f,
    0.0f,
    light,
    dark};
  TEXTURE::lay(
    {.shader = ::SHADER,
     .texture = held->second.texture,
     .crop = ::shared(placed.to, placed.crop)},
    GFX::pack(block), pass);
}

void PIXELS::VIEWS::PLATE::destroy(Whole plate) {
  const auto held = ::plates.find(plate);
  if (held == ::plates.end()) return;
  TEXTURE::retire(held->second.texture);
  ::plates.erase(held);
}

void PIXELS::VIEWS::PLATE::close() { ::plates.clear(); }
