// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "views.draft.internal.hpp"
#include "views.frame.hpp"
#include "views.surface.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using DRAFT::state;
using DRAFT::Told;

struct Frame {
  Whole tiles = 0, uploads = 0;
};

Told last, now;
Frame frame;
Flag over = false;

void counted() {
  const auto [tiles, before] = std::exchange(::frame, {});
  if (tiles == 0) return;
  const Whole carried = SURFACE::GET::uploads() - before;
  ::now.same = ::now.same && SURFACE::GET::last() == TEXTURE::GET::frame();
  if (tiles <= ::now.touched) return;
  ::now.touched = tiles;
  ::now.uploads = carried;
}

void turned() {
  ::counted();
  if (std::exchange(::over, false)) ::last = std::exchange(::now, {});
  if (!state().landed) return;
  SURFACE::back(state().document, DRAFT::NAME);
  state() = {};
}

const Flag filed =
  VIEWS::offer(Turn{.name = DRAFT::NAME, .stage = AFTER, .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::DRAFT::laid(Whole tiles) {
  ::frame = {tiles, SURFACE::GET::uploads()};
}

void PIXELS::VIEWS::DRAFT::ended(Whole pixels) {
  ::now.laid = pixels;
  ::over = true;
}

auto PIXELS::VIEWS::DRAFT::GET::told() -> const Told& { return ::last; }
