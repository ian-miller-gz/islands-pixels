// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "marquee.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using TOOLS::SELECT::Rule;

constexpr STRING::Hot PAGE = "tools", OPTIONS = "marquee.options";
constexpr STRING::Hot LASSO = "lasso.options";
constexpr Float DEEP = 84.0f;
constexpr Whole ASKED = 10;

struct Switch {
  STRING::Hot id = "";
  Flag Rule::*held = nullptr;
  auto (*idle)(const Rule &rule) -> Flag = nullptr;
};
const Switch SWITCHES[] = {
  {"marquee.fixed", &Rule::fixed, [](const Rule &) { return false; }},
  {"marquee.snapped", &Rule::snapped, [](const Rule &) { return false; }},
  {"marquee.square", &Rule::square,
   [](const Rule &rule) { return rule.fixed || rule.snapped; }},
  {"marquee.centred", &Rule::centred,
   [](const Rule &rule) { return rule.snapped; }}};

struct Side {
  STRING::Hot id = "";
  Whole PICTURE::Size::*held = nullptr;
};
constexpr Side SIDES[] = {
  {"marquee.width", &PICTURE::Size::w}, {"marquee.height", &PICTURE::Size::h}};

void switched(GUI::Handle page, Rule &rule) {
  for (const auto &[id, held, idle] : ::SWITCHES) {
    if (!idle(rule)) rule.*held = CELLS::ticked(page, id, rule.*held);
    CELLS::tick(page, id, rule.*held);
    CELLS::dim(page, id, idle(rule));
  }
}

void sized(GUI::Handle page, Rule &rule) {
  constexpr Integer MOST = PICTURE::MOST;
  for (const auto &[id, held] : ::SIDES) {
    Whole &side = rule.size.*held;
    const Integer given = NUMBER::given(page, id, Integer(side));
    if (rule.fixed) side = Whole(std::clamp(given, Integer{1}, MOST));
    NUMBER::write(page, {id, Integer(side), 1, MOST});
    CELLS::dim(page, id, !rule.fixed);
  }
}

void turned() {
  const STRING::Hot hand = MARQUEE::hand();
  if (*hand == '\0') return;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  if (!MARQUEE::boxed(hand)) return SELECTION::hang(page, {::LASSO});
  Rule &rule = MARQUEE::rule(hand);
  ::switched(page, rule);
  ::sized(page, rule);
  SELECTION::hang(page, {::OPTIONS, ::DEEP});
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::OPTIONS, .stage = TURN, .rank = ::ASKED, .turn = ::turned});

}  // namespace
