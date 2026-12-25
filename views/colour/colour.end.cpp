// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <string_view>

#include "colour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Answer;
namespace NATIVE = INPUT::KEYS;

constexpr std::string_view AREAS[] = {"Palette", "Program"};

auto escaped(Flag) -> Answer {
  COLOUR::forsake();
  if (!GUI::GET::editing(RAISED::GET::page()).empty()) return HEARING::PASSED;
  return COLOUR::drop() || PRESS::drop() ? HEARING::TAKEN : HEARING::PASSED;
}

auto undone(Flag repeated) -> Answer {
  if (repeated || COLOUR::drop() || PRESS::drop()) return HEARING::TAKEN;
  if (!COLOUR::GET::differs()) {
    RAISED::lower();
    return HEARING::PASSED;
  }
  COLOUR::back(COLOUR::GET::first());
  return HEARING::TAKEN;
}

auto entered(Flag) -> Answer {
  if (GUI::GET::editing(RAISED::GET::page()).empty()) RAISED::lower();
  return HEARING::TAKEN;
}

struct Key {
  KEYS::Row row;
  auto (*hear)(Flag repeated) -> Answer = nullptr;
};
const Key KEYED[] = {
  {{.chord = {.code = NATIVE::ESCAPE}}, ::escaped},
  {{.chord = {.code = 'Z', .control = true}}, ::undone},
  {{.chord = {.action = NATIVE::ENTER}}, ::entered}};

auto edits(const KEYS::Chord &struck) -> Flag {
  const HEARING::Act act = HEARING::GET::act(struck);
  return act.edits || std::ranges::contains(::AREAS, act.row.area);
}

auto stray(const KEYS::Chord &struck) -> Flag {
  return struck.action == NATIVE::TEXT && !struck.control &&
         !GUI::GET::editing(RAISED::GET::page()).empty();
}

}  // namespace

auto PIXELS::VIEWS::COLOUR::heard(const KEYS::Chord &struck, Flag repeated)
  -> Answer {
  for (const Key &key : ::KEYED)
    if (KEYS::met(key.row, struck)) return key.hear(repeated);
  if (::stray(struck)) return HEARING::TAKEN;
  if (::edits(struck)) RAISED::lower();
  return HEARING::PASSED;
}

auto PIXELS::VIEWS::COLOUR::leaving(RAISED::Leaving how) -> Flag {
  const Flag kept = how != RAISED::ESCAPE;
  const GUI::Handle page = RAISED::GET::page();
  GUI::edit(page, "");
  if (kept) read(page);
  end(kept);
  return true;
}
