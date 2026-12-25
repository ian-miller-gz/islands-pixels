// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.brush.hpp"

#include <algorithm>
#include <string_view>

#include "views.draft.hpp"
#include "views.roster.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using BRUSH::Choice;

struct Kept {
  STRING::Hot tool = "";
  Choice choice;
};
Kept kept[] = {
  {BRUSH::PENCIL, {{1, true}, true}},
  {BRUSH::WIDE, {{8, true}, false}},
  {BRUSH::ERASER, {{8, true}, false}}};

Whole shared = DRAFT::ALL;

auto found(std::string_view tool) -> Kept * {
  Kept *at = std::ranges::find(
    ::kept, tool, [](const Kept &one) { return std::string_view(one.tool); });
  return at == std::end(::kept) ? nullptr : at;
}

auto held() -> Kept * { return ::found(ROSTER::GET::hand().name); }

}  // namespace

void PIXELS::VIEWS::BRUSH::choose(const String &tool, const Choice &choice) {
  Kept *kept = ::found(tool);
  if (kept == nullptr) return;
  Choice &now = kept->choice = choice;
  now.tip.size = std::clamp(choice.tip.size, Whole{1}, TOOLS::BRUSH::MOST);
  if (tool == PENCIL || choice.pattern == TOOLS::PATTERN::SMOOTH)
    now.pattern = SOLID;
  now.level =
    std::clamp(choice.level, Whole{1}, TOOLS::PATTERN::levels(now.pattern));
}

auto PIXELS::VIEWS::BRUSH::GET::hand() -> STRING::Hot {
  const Kept *kept = ::held();
  return kept == nullptr ? "" : kept->tool;
}

auto PIXELS::VIEWS::BRUSH::GET::choice() -> const Choice & {
  return choice(ROSTER::GET::hand().name);
}

auto PIXELS::VIEWS::BRUSH::GET::choice(const String &tool) -> const Choice & {
  const Kept *kept = ::found(tool);
  return kept == nullptr ? ::kept->choice : kept->choice;
}

void PIXELS::VIEWS::BRUSH::share(Whole tiles) { ::shared = tiles; }

auto PIXELS::VIEWS::BRUSH::GET::share() -> Whole { return ::shared; }
