// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.shapes.hpp"

#include <algorithm>
#include <string_view>

#include "views.roster.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SHAPES::Choice;

struct Kept {
  STRING::Hot tool = "";
  Choice choice;
};
Kept kept[] = {{SHAPES::LINE}, {SHAPES::RECTANGLE}, {SHAPES::ELLIPSE}};

SHAPES::Told last;

auto found(std::string_view tool) -> Kept * {
  Kept *at = std::ranges::find(
    ::kept, tool, [](const Kept &one) { return std::string_view(one.tool); });
  return at == std::end(::kept) ? nullptr : at;
}

auto held() -> Kept * { return ::found(ROSTER::GET::hand().name); }

}  // namespace

void PIXELS::VIEWS::SHAPES::choose(const String &tool, const Choice &choice) {
  Kept *kept = ::found(tool);
  if (kept == nullptr) return;
  TOOLS::SHAPE::Pen &pen = (kept->choice = choice).pen;
  pen.size = std::clamp(pen.size, Whole{1}, MOST);
  pen.filled = pen.filled && tool != LINE;
}

void PIXELS::VIEWS::SHAPES::tell(const Told &told) { ::last = told; }

auto PIXELS::VIEWS::SHAPES::GET::hand() -> STRING::Hot {
  const Kept *kept = ::held();
  return kept == nullptr ? "" : kept->tool;
}

auto PIXELS::VIEWS::SHAPES::GET::choice() -> const Choice & {
  return choice(ROSTER::GET::hand().name);
}

auto PIXELS::VIEWS::SHAPES::GET::choice(const String &tool) -> const Choice & {
  const Kept *kept = ::found(tool);
  return kept == nullptr ? ::kept->choice : kept->choice;
}

auto PIXELS::VIEWS::SHAPES::GET::told() -> const Told & { return ::last; }
