// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <optional>

#include "../convert.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace REDUCE = CONVERT::REDUCE;
namespace SIZE = CONVERT::SIZE;

constexpr STRING::Hot USE =
  "reduce <width> <height> [average | detail | nearest] [soft]";
constexpr STRING::Hot SOFT = "soft";
constexpr STRING::Hot WAYS[] = {"average", "detail", "nearest"};
constexpr Whole WIDE = 1, HIGH = 2, REST = 3;

auto sided(const Vector<String> &said) -> std::optional<SIZE::Sides> {
  const Whole w = STRING::number<Whole>(said[WIDE]);
  const Whole h = STRING::number<Whole>(said[HIGH]);
  const PICTURE::Size size =
    DOCUMENTS::GET::picture(DOCUMENTS::GET::front()).size;
  if (w == 0 && h == 0) return {};
  if (w != 0 && h != 0) return SIZE::Sides{w, h};
  const SIZE::Sides source{size.w, size.h};
  return w == 0 ? SIZE::across(source, h) : SIZE::down(source, w);
}

auto chosen(const Vector<String> &said, REDUCE::Choice &choice) -> Flag {
  Whole at = REST;
  if (at < said.size())
    if (const auto *way = std::ranges::find(WAYS, said[at]);
        way != std::end(WAYS)) {
      choice.way = REDUCE::Way(way - WAYS);
      ++at;
    }
  if (at < said.size() && said[at] == SOFT) {
    choice.soft = true;
    ++at;
  }
  return at == said.size();
}

void reduced(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (DOCUMENTS::GET::front() == 0)
    return COMMANDS::refused(session, "no picture");
  REDUCE::Choice choice;
  const auto sides = said.size() < REST ? std::nullopt : ::sided(said);
  if (!sides || !::chosen(said, choice)) return COMMANDS::refused(session, USE);
  choice.sides = *sides;
  if (const String why = VIEWS::CONVERSION::begin(choice); !why.empty())
    COMMANDS::refused(session, why);
}

const Flag filed = COMMANDS::offer({"reduce", "", USE, ::reduced});

}  // namespace
