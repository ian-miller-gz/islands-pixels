// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../keys.hpp"

namespace PIXELS::VIEWS::HEARING {

struct Struck {
  KEYS::Chord chord;
  Flag stands = false;
  Flag repeated = false;
};

auto struck() -> Struck;

void met(const Struck &struck);

auto gated(const Struck &struck) -> Flag;

auto silenced(const KEYS::Chord &chord) -> Flag;

auto view() -> STRING::Hot;

}  // namespace PIXELS::VIEWS::HEARING
