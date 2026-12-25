// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "../../text.hpp"
#include "raised.menu.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using MENU::Line;
using MENU::Row;

constexpr Whole GROUP = 100;

auto filed() -> Vector<Row> & {
  static Vector<Row> rows;
  return rows;
}

auto drawn(const Row &row, Flag begins) -> Line {
  return {
    .text = PIXELS::TEXT::get(row.id),
    .key = *row.key == '\0' ? String() : HEARING::spelled("", row.key),
    .able = row.able == nullptr || row.able(),
    .ticked = row.ticked != nullptr && row.ticked(),
    .begins = begins,
    .act = row.act};
}

}  // namespace

auto PIXELS::VIEWS::MENU::offer(const Row &row) -> Flag {
  const auto place = [](const Row &one) {
    return std::tuple(
      std::string_view(one.menu), one.rank, std::string_view(one.id));
  };
  Vector<Row> &rows = ::filed();
  rows.insert(std::ranges::upper_bound(rows, place(row), {}, place), row);
  return true;
}

auto PIXELS::VIEWS::MENU::lines(STRING::Hot menu) -> Vector<Line> {
  Vector<Line> lines;
  Whole last = 0;
  for (const Row &row : ::filed()) {
    if (std::string_view(row.menu) != menu) continue;
    const Flag begins = !lines.empty() && row.rank - last >= ::GROUP;
    lines.push_back(::drawn(row, begins));
    last = row.rank;
  }
  return lines;
}
