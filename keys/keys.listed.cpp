// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>
#include <utility>

#include "keys.hpp"

namespace {
using namespace PIXELS::KEYS;

constexpr STRING::Hot HEAD = "keys";
constexpr Char STOP = '.';
constexpr Char RISE = 'a' - 'A';

auto written(Char sign) -> Flag {
  return (sign >= 'a' && sign <= 'z') || (sign >= '0' && sign <= '9');
}

auto lowered(Char sign) -> Char {
  return sign >= 'A' && sign <= 'Z' ? Char(sign + ::RISE) : sign;
}

auto place(const Row &row, Whole act) {
  const Chord chord = folded(row.chord);
  return std::tuple(act, !chord.shift, chord.action, chord.code);
}

}  // namespace

auto PIXELS::KEYS::id(const Row &row) -> String {
  String id = ::HEAD;
  for (const std::string_view text : {row.area, row.act}) {
    if (id.back() != ::STOP) id += ::STOP;
    for (const Char sign : text) {
      const Char low = ::lowered(sign);
      if (::written(low))
        id += low;
      else if (id.back() != ::STOP)
        id += ::STOP;
    }
  }
  while (id.back() == ::STOP) id.pop_back();
  return id;
}

auto PIXELS::KEYS::alike(const Row &one, const Row &other) -> Flag {
  return std::string_view(one.area) == other.area &&
         std::string_view(one.act) == other.act;
}

auto PIXELS::KEYS::listed(Vector<Row> rows, const Vector<String> &order)
  -> Vector<Row> {
  Vector<std::pair<Whole, Row>> placed;
  for (const Row &row : rows)
    placed.emplace_back(
      Whole(std::ranges::find(order, id(row)) - order.begin()), row);
  std::ranges::stable_sort(
    placed, {}, [](const auto &one) { return ::place(one.second, one.first); });
  std::ranges::transform(placed, rows.begin(), &std::pair<Whole, Row>::second);
  return rows;
}
