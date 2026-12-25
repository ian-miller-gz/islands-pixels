// SPDX-License-Identifier: AGPL-3.0-or-later
#include "keys.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace VALUES = SESSION::VALUES;

constexpr STRING::Hot SWITCH = "keys.plain";

Flag letters = true;

auto stands() -> Flag { return ::letters; }

void stand(Flag on) { ::letters = on; }

auto offered() -> Flag {
  HEARING::silence(VIEWS::KEYS::silenced);
  return VALUES::offer(VALUES::flagged<::stands, ::stand>("letters", true));
}

const Flag filed = ::offered();

}  // namespace

auto PIXELS::VIEWS::KEYS::silenced() -> Flag { return !::letters; }

void PIXELS::VIEWS::KEYS::tick(GUI::Handle page) {
  ::letters = CELLS::ticked(page, ::SWITCH, ::letters);
  CELLS::tick(page, ::SWITCH, ::letters);
}
