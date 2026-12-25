// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.clipboard.hpp"

#include <utility>

namespace {
PIXELS::TOOLS::CLIP::Clip held;
}  // namespace

void PIXELS::SESSION::CLIPBOARD::keep(TOOLS::CLIP::Clip clip) {
  ::held = std::move(clip);
}

auto PIXELS::SESSION::CLIPBOARD::GET::held() -> Flag {
  return ::held.mask != nullptr;
}

auto PIXELS::SESSION::CLIPBOARD::GET::clip() -> const TOOLS::CLIP::Clip& {
  return ::held;
}
