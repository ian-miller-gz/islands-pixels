// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <utility>

#include "../cartridge.hpp"
#include "views.roster.met.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS::ROSTER;

constexpr std::string_view FIRST = "pencil";

STRING::Hot held = "";

auto filed() -> Vector<Tool> & {
  static Vector<Tool> rows;
  return rows;
}

auto hearers() -> Vector<Hearer> & {
  static Vector<Hearer> rows;
  return rows;
}

auto used() -> Vector<String> & {
  static Vector<String> names;
  return names;
}

auto order(const Tool &tool) -> std::pair<Whole, Whole> {
  const auto at = std::ranges::find(::used(), String(tool.name));
  return {Whole(at - ::used().begin()), tool.rank};
}

auto found(std::string_view name) -> const Tool * {
  const auto at = std::ranges::find(::filed(), name, [](const Tool &one) {
    return std::string_view(one.name);
  });
  return at == ::filed().end() ? nullptr : &*at;
}

auto named(const auto &row) { return std::string_view(row.name); }

}  // namespace

auto PIXELS::VIEWS::ROSTER::offer(const Tool &tool) -> Flag {
  Vector<Tool> &rows = ::filed();
  const auto by = [](const Tool &one) { return ::named(one); };
  rows.insert(std::ranges::upper_bound(rows, ::named(tool), {}, by), tool);
  return true;
}

auto PIXELS::VIEWS::ROSTER::offer(const Hearer &hearer) -> Flag {
  ::hearers().push_back(hearer);
  std::ranges::sort(
    ::hearers(), {}, [](const Hearer &one) { return ::named(one); });
  return true;
}

void PIXELS::VIEWS::ROSTER::take(STRING::Hot name) {
  const Tool *tool = ::found(name);
  const STRING::Hot from = GET::hand().name;
  if (tool == nullptr || std::string_view(from) == name) return;
  std::erase(::used(), String(from));
  ::used().insert(::used().begin(), from);
  std::erase(::used(), String(tool->name));
  ::used().insert(::used().begin(), tool->name);
  ::held = tool->name;
  for (const Hearer &hearer : ::hearers()) hearer.turned(from, ::held);
}

auto PIXELS::VIEWS::ROSTER::met(const KEYS::Chord &struck, Flag repeated)
  -> Flag {
  const Tool *next = nullptr;
  const Tool &hand = GET::hand();
  Flag heard = false;
  for (const Tool &tool : ::filed()) {
    if (!KEYS::met(tool.key, struck)) continue;
    heard = true;
    if (::named(tool) == ::named(hand)) continue;
    if (next == nullptr || ::order(tool) < ::order(*next)) next = &tool;
  }
  if (next != nullptr && !repeated) take(next->name);
  return heard;
}

auto PIXELS::VIEWS::ROSTER::GET::hand() -> const Tool & {
  static const Tool none;
  const Tool *tool = ::found(*::held == '\0' ? ::FIRST : ::held);
  return tool == nullptr ? none : *tool;
}

auto PIXELS::VIEWS::ROSTER::GET::tools() -> const Vector<Tool> & {
  return ::filed();
}
