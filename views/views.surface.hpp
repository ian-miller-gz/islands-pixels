// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>

#include "../composite.hpp"

namespace PIXELS::VIEWS::SURFACE {

constexpr Whole SHARE = 64;

constexpr Whole KEPT = 4;

struct Rectangle {
  Float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
};

struct Grid {
  Float w = 0.0f, h = 0.0f, x = 0.0f, y = 0.0f;
  Flag pixels = false, cells = false;
  Float faint = 0.25f, strong = 0.5f;
};

struct Look {
  Whole document = 0;
  Rectangle crop;
  Float left = 0.0f, top = 0.0f;
  Float scale = 1.0f;
  Whole halves = 0;
  Rectangle checker;
  Float square = 8.0f;
  Flag checkered = true;
  Flag bare = false;
  Grid grid;
};

void lay(Whole region, const Look &look, GFX::Pass &pass);

struct Over {
  STRING::Hot name = "";
  Whole rank = 0;
  void (*lay)(Whole region, const Look &look, GFX::Pass &pass) = nullptr;
};

auto offer(const Over &over) -> Flag;

auto show(
  Whole document, STRING::Hot whose, const PICTURE::Picture &picture,
  Whole live = 0) -> Flag;

void back(Whole document, STRING::Hot whose);

void close();

namespace GET {

auto shown(Whole document) -> const PICTURE::Picture &;

auto trial(Whole document) -> STRING::Hot;

auto lays() -> Whole;

auto uploads() -> Whole;

auto last() -> Whole;

auto behind() -> Whole;

auto waiting(Whole document) -> Whole;

}  // namespace GET

}  // namespace PIXELS::VIEWS::SURFACE
