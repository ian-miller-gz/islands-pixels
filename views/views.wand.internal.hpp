// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "views.wand.hpp"

namespace PIXELS::VIEWS::WAND {

struct Asked {
  PICTURE::Cell at;
  Flag grey = false;
  Whole layer = 0;
  Choice choice;
  SELECTION::Join join = TOOLS::SELECT::NEW;
  PICTURE::Picture read;
  std::shared_ptr<TOOLS::WAND::Work> work;
  Whole frames = 0;
  Float since = 0.0f;
};

auto asked() -> Map<Whole, Asked> &;

void begin(Whole document);

void tell(const Told &told);

}  // namespace PIXELS::VIEWS::WAND
