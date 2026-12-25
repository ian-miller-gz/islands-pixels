// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>

namespace PIXELS::VIEWS {

enum Stage { HEAD, TURN, DRAW, AFTER };

struct Turn {
  STRING::Hot name = "";
  Stage stage = TURN;
  Whole rank = 0;
  void (*turn)() = nullptr;
};

auto offer(const Turn &turn) -> Flag;

struct Drawn {
  STRING::Hot name = "";
  Whole rank = 0;
  void (*lay)(GFX::Pass &pass) = nullptr;
};

auto offer(const Drawn &drawn) -> Flag;

auto open(STRING::Hot assets) -> Status;

void frame();

void close();

namespace GET {

auto seconds() -> Float;

}  // namespace GET

}  // namespace PIXELS::VIEWS
