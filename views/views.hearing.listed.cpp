// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <ranges>

#include "../cartridge.hpp"
#include "../text.hpp"
#include "views.hearing.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot SIGN = "Sign";

auto called(const String &name) -> String {
  const String id = KEYS::id({.area = ::SIGN, .act = name.c_str()});
  return PIXELS::TEXT::stated(id) ? PIXELS::TEXT::get(id) : name;
}

auto order() -> Vector<String> {
  Vector<String> ids;
  std::ranges::transform(
    PIXELS::TEXT::GET::rows(), std::back_inserter(ids),
    [](const auto &row) { return row.first; });
  return ids;
}

}  // namespace

auto PIXELS::VIEWS::HEARING::spelled(const KEYS::Row &row) -> String {
  return KEYS::spelled(row, ::called);
}

auto PIXELS::VIEWS::HEARING::spelled(
  std::string_view area, std::string_view act) -> String {
  const Vector<KEYS::Row> &rows = GET::listed();
  const auto at = std::ranges::find_if(rows, [&](const KEYS::Row &row) {
    return act == row.act && (area.empty() || area == row.area);
  });
  if (at == rows.end()) return {};
  Vector<KEYS::Row> keys;
  std::ranges::copy_if(rows, std::back_inserter(keys), [&](const auto &row) {
    return KEYS::alike(row, *at);
  });
  return KEYS::spelled(keys, ::called);
}

auto PIXELS::VIEWS::HEARING::GET::listed() -> const Vector<KEYS::Row> & {
  static Vector<KEYS::Row> rows;
  static Whole generation = NONE;
  const Whole now = PIXELS::TEXT::GET::generation();
  if (generation == now && rows.size() == GET::rows().size()) return rows;
  generation = now;
  rows = KEYS::listed(GET::rows(), ::order());
  return rows;
}
