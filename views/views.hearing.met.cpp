// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "views.hearing.hpp"
#include "views.hearing.struck.hpp"
#include "views.roster.met.hpp"
#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Act;
using HEARING::Struck;

struct Last {
  KEYS::Row row;
  void (*act)() = nullptr;
};
const Last LASTS[] = {
  {{.chord = {.code = INPUT::KEYS::ESCAPE}}, STEPS::escape},
  {{.chord = {.action = INPUT::KEYS::ENTER}}, STEPS::enter}};

auto filed() -> Vector<Act> & {
  static Vector<Act> rows;
  return rows;
}

auto seen(const Act &one, std::string_view view) -> Flag {
  return std::string_view(one.row.view) == view;
}

auto acted(const Struck &struck, std::string_view view) -> Flag {
  return std::ranges::any_of(::filed(), [&](const Act &one) {
    if (!::seen(one, view) || !KEYS::met(one.row, struck.chord)) return false;
    if (one.edits && STEPS::GET::standing()) return false;
    if (!KEYS::acts(one.row, struck.repeated)) return true;
    return one.act != nullptr && one.act();
  });
}

}  // namespace

auto PIXELS::VIEWS::HEARING::offer(const Act &act) -> Flag {
  const auto place = [](const Act &one) {
    return std::tuple(
      std::string_view(one.row.area), std::string_view(one.row.act));
  };
  Vector<Act> &rows = ::filed();
  rows.insert(std::ranges::upper_bound(rows, place(act), {}, place), act);
  return true;
}

void PIXELS::VIEWS::HEARING::met(const Struck &struck) {
  if (gated(struck) || silenced(struck.chord)) return;
  const std::string_view focus = view();
  if (!focus.empty() && ::acted(struck, focus)) return;
  if (::acted(struck, "")) return;
  if (ROSTER::met(struck.chord, struck.repeated) || struck.repeated) return;
  for (const Last &last : ::LASTS)
    if (KEYS::met(last.row, struck.chord)) last.act();
}

auto PIXELS::VIEWS::HEARING::GET::act(const KEYS::Chord &struck) -> Act {
  for (const std::string_view view : {std::string_view(HEARING::view()), {}})
    for (const Act &one : ::filed())
      if (::seen(one, view) && KEYS::met(one.row, struck)) return one;
  return {};
}

auto PIXELS::VIEWS::HEARING::GET::rows() -> const Vector<KEYS::Row> & {
  static Vector<KEYS::Row> rows;
  const Vector<ROSTER::Tool> &tools = ROSTER::GET::tools();
  if (rows.size() == ::filed().size() + tools.size()) return rows;
  rows.clear();
  for (const Act &act : ::filed()) rows.push_back(act.row);
  for (const ROSTER::Tool &tool : tools) rows.push_back(tool.key);
  return rows;
}
