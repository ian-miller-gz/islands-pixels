// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>

#include "../picture.hpp"

namespace PIXELS::VIEWS::TEXTURE {

auto create(PICTURE::Size size) -> GFX::Handle;

void retire(GFX::Handle texture);

struct Drawing {
  STRING::Hot shader = "";
  GFX::Handle texture = GFX::NONE;
  GFX::Viewport crop = {};
};

void lay(const Drawing &drawing, Vector<Byte> block, GFX::Pass &pass);

void close();

struct Greys {
  GFX::Color light, dark;
};

namespace GET {

auto greys() -> const Greys &;

auto frame() -> Whole;

}  // namespace GET

}  // namespace PIXELS::VIEWS::TEXTURE
