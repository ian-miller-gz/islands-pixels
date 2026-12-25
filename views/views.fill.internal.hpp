// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "views.fill.hpp"

namespace PIXELS::VIEWS::FILL {

struct Asked {
  PICTURE::Cell at;
  Choice choice;
  PICTURE::Colour colour;
  std::shared_ptr<TOOLS::FILL::Work> work;
  Whole frames = 0;
  Float since = 0.0f;
};

auto asked() -> Map<Whole, Asked> &;

void begin(Whole document);

void tell(const Told &told);

}  // namespace PIXELS::VIEWS::FILL
