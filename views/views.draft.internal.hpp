// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "views.draft.hpp"

namespace PIXELS::VIEWS::DRAFT {

constexpr STRING::Hot NAME = "draft";

struct Standing {
  Whole document = 0;
  std::shared_ptr<TOOLS::DRAFT::Draft> draft;
  Whole share = SHARE;
  Whole owed = 0;
  Flag landing = false;
  Flag handed = false;
  Flag landed = false;
};

auto state() -> Standing &;

void finish();

void laid(Whole tiles);

void ended(Whole pixels);

}  // namespace PIXELS::VIEWS::DRAFT
