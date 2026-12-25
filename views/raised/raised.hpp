// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/gui/gui.hpp>

#include "../views.hearing.hpp"
#include "raised.seat.hpp"

namespace PIXELS::VIEWS::RAISED {

constexpr Float HEAD = 28.0f;

struct Control {
  STRING::Hot page = "", id = "";
};

enum Leaving { ESCAPE, BUTTON, OUTSIDE, REPLACED, CALLED };

struct Window {
  STRING::Hot name = "";
  STRING::Hot panel = "";
  STRING::Hot title = "";
  STRING::Hot first = "";
  STRING::Hot call = "";
  Seat seat = BESIDE;
  auto (*within)(GUI::Position at) -> Flag = nullptr;
  auto (*hear)(const KEYS::Chord &struck, Flag repeated)
    -> HEARING::Answer = nullptr;
  Flag lets = false;
  void (*opened)() = nullptr;
  void (*turn)() = nullptr;
  void (*under)(GFX::Pass &pass, const GFX::Viewport &inside) = nullptr;
  auto (*leaving)(Leaving how) -> Flag = nullptr;
};

auto offer(const Window &window) -> Flag;

void raise(STRING::Hot name, const Control &at);

void lower();

void title(STRING::Hot id);

void rest(STRING::Hot page, STRING::Hot panel);

namespace GET {

auto standing() -> STRING::Hot;

auto at() -> const Control &;

auto page() -> GUI::Handle;

auto inside() -> GFX::Viewport;

}  // namespace GET

}  // namespace PIXELS::VIEWS::RAISED
