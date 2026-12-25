// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using BRUSH::Choice;

constexpr STRING::Hot TOLD =
  "brush pattern [solid | <pattern> <density> [both]]";
constexpr STRING::Hot SOLID = "solid", BOTH = "both";
constexpr Whole KIND = 2, LEVEL = 3, PAIR = 4;

auto named(PATTERNS::Kind kind) -> STRING::Hot {
  return kind == BRUSH::SOLID ? ::SOLID : PATTERNS::name(kind);
}

void told(SHELL::Session &session) {
  const Choice &choice = BRUSH::GET::choice();
  session.print(
    std::format(
      "brush pattern {} {} density {} second {} laid {}", BRUSH::GET::hand(),
      ::named(choice.pattern), choice.level, choice.both ? "yes" : "no",
      DRAFT::GET::told().laid));
}

void chosen(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == ::KIND) return ::told(session);
  const Flag solid = said[::KIND] == ::SOLID;
  const auto kind = solid ? BRUSH::SOLID : PATTERNS::named(said[::KIND]);
  if (!kind || (!solid && said.size() <= ::LEVEL))
    return COMMANDS::refused(session, ::TOLD);
  Choice choice = BRUSH::GET::choice();
  choice.pattern = *kind;
  choice.level = solid ? 1 : STRING::number<Whole>(said[::LEVEL]);
  choice.both = said.size() > ::PAIR && said[::PAIR] == ::BOTH;
  BRUSH::choose(BRUSH::GET::hand(), choice);
}

const Flag filed = COMMANDS::offer({"brush", "pattern", ::TOLD, ::chosen});

}  // namespace
