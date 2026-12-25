// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "views.stages.hpp"

namespace {
using namespace PIXELS;
using VIEWS::Drawn;
using VIEWS::Turn;

auto turns() -> Vector<Turn> & {
  static Vector<Turn> rows;
  return rows;
}

auto drawings() -> Vector<Drawn> & {
  static Vector<Drawn> rows;
  return rows;
}

auto place(const Turn &row) {
  return std::tuple(row.stage, row.rank, std::string_view(row.name));
}

auto place(const Drawn &row) {
  return std::tuple(row.rank, std::string_view(row.name));
}

template <typename Row>
auto filed(Vector<Row> &rows, const Row &row) -> Flag {
  const auto at =
    std::ranges::upper_bound(rows, row, [](const Row &one, const Row &other) {
      return ::place(one) < ::place(other);
    });
  rows.insert(at, row);
  return true;
}

}  // namespace

auto PIXELS::VIEWS::offer(const Turn &turn) -> Flag {
  return ::filed(::turns(), turn);
}

auto PIXELS::VIEWS::offer(const Drawn &drawn) -> Flag {
  return ::filed(::drawings(), drawn);
}

void PIXELS::VIEWS::STAGES::run(Stage stage) {
  for (const Turn &row : ::turns())
    if (row.stage == stage) row.turn();
}

void PIXELS::VIEWS::STAGES::lay(GFX::Pass &pass) {
  for (const Drawn &row : ::drawings()) row.lay(pass);
}
