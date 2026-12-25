// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <memory>

#include "views.sized.hpp"

namespace PIXELS::VIEWS::SIZED {

struct Asked {
  Whole document = 0;
  Frame frame;
  std::shared_ptr<PICTURE::FRAME::Work> work;
};

auto asked() -> Asked &;
void begin();
void lower();

}  // namespace PIXELS::VIEWS::SIZED
