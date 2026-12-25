// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../work.hpp"
#include "views.surface.internal.hpp"

namespace PIXELS::VIEWS::SURFACE {

struct Task {
  Whole stamp = 0, version = 0;
  Span span;
  PICTURE::Picture picture;
  Vector<Whole> tiles;
  Vector<Made> rows;
};

auto rest() -> Task;

void ask(const Screen &screen, Vector<Whole> tiles, Whole level);

void join();

}  // namespace PIXELS::VIEWS::SURFACE
