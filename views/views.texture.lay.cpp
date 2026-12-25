// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include <cartridge/interface.hpp>
#include <island/graphics/backend/pipelines.hpp>
#include <island/graphics/backend/resources.hpp>

#include "views.texture.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot SHADERS = "shaders/";
constexpr STRING::Hot VERTEX = "canvas.vertex", FRAGMENT = ".fragment";
constexpr Whole CORNERS = 3;

struct Kept {
  Map<String, GFX::Handle> families;
  GFX::Handle sampler = GFX::NONE;
};

Kept kept;

auto family(STRING::Hot shader, Whole block) -> GFX::Handle {
  const auto found = ::kept.families.find(shader);
  if (found != ::kept.families.end()) return found->second;
  const String home = CARTRIDGE::GET::asset(::SHADERS);
  const GFX::Handle made = GFX::PIPELINES::FAMILIES::create(
    {.vertex = {.path = home + ::VERTEX},
     .fragment = {
       .path = home + shader + ::FRAGMENT,
       .samplers = 1,
       .uniforms = {block}}});
  ::kept.families.emplace(shader, made);
  return made;
}

auto sampler() -> GFX::Handle {
  if (::kept.sampler == GFX::NONE) ::kept.sampler = GFX::SAMPLERS::create();
  return ::kept.sampler;
}

auto wide(const GFX::Viewport &crop) -> GFX::Viewport {
  const Float x = std::floor(crop.x), y = std::floor(crop.y);
  return {x, y, std::ceil(crop.x + crop.w) - x, std::ceil(crop.y + crop.h) - y};
}

}  // namespace

void PIXELS::VIEWS::TEXTURE::lay(
  const Drawing &drawing, Vector<Byte> block, GFX::Pass &pass) {
  const auto &[shader, texture, crop] = drawing;
  if (texture == GFX::NONE || crop.w <= 0.0f || crop.h <= 0.0f) return;
  pass.draws.push_back(
    {.pipeline = ::family(shader, block.size()),
     .uniforms = {std::move(block)},
     .fragment = {.samplers = {{texture, ::sampler()}}},
     .count = ::CORNERS,
     .scissor = ::wide(crop)});
}

void PIXELS::VIEWS::TEXTURE::sweep() {
  for (const auto &[shader, family] : ::kept.families)
    GFX::PIPELINES::FAMILIES::destroy(family);
}

void PIXELS::VIEWS::TEXTURE::forget() { ::kept = {}; }
