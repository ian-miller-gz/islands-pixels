// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.face.hpp"
#include "views.frame.hpp"
#include "views.texture.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot NAME = "texture", PAGE = "pixels";
constexpr STRING::Hot LIGHT = "canvas.light", DARK = "canvas.dark";
constexpr Whole LATER = 2;
constexpr Whole GONE = 16;

struct Old {
  GFX::Handle texture = GFX::NONE;
  Whole frame = 0;
};

Vector<Old> retired;
Whole frames = 0, gone = 0;

void swept() {
  const auto due = [](const Old &old) { return old.frame <= ::frames; };
  for (const Old &old : ::retired)
    if (due(old)) GFX::TEXTURES::destroy(old.texture);
  ::gone += std::erase_if(::retired, due);
  if (::gone < ::GONE) return;
  TEXTURE::sweep();
  ::gone = 0;
}

void turned() {
  ++::frames;
  ::swept();
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = HEAD, .turn = ::turned});

}  // namespace

auto PIXELS::VIEWS::TEXTURE::create(PICTURE::Size size) -> GFX::Handle {
  return size.w == 0 || size.h == 0 ? GFX::NONE
                                    : GFX::TEXTURES::create(size.w, size.h);
}

void PIXELS::VIEWS::TEXTURE::retire(GFX::Handle texture) {
  if (texture != GFX::NONE) ::retired.push_back({texture, ::frames + ::LATER});
}

void PIXELS::VIEWS::TEXTURE::close() {
  for (const Old &old : std::exchange(::retired, {}))
    GFX::TEXTURES::destroy(old.texture);
  forget();
}

auto PIXELS::VIEWS::TEXTURE::GET::greys() -> const Greys & {
  static Greys greys;
  static Whole read = NONE;
  const Whole turns = FACE::GET::turns();
  if (std::exchange(read, turns) == turns) return greys;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  greys = {
    GUI::GET::style(page, ::LIGHT).color, GUI::GET::style(page, ::DARK).color};
  return greys;
}

auto PIXELS::VIEWS::TEXTURE::GET::frame() -> Whole { return ::frames; }
