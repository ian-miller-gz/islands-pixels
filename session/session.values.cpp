// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../cartridge.hpp"
#include "session.places.hpp"
#include "session.values.write.hpp"

namespace {
using namespace PIXELS;
using SESSION::VALUES::Row;

auto filed() -> Vector<Row> & {
  static Vector<Row> rows;
  return rows;
}

auto before(const Row &one, const Row &two) -> Flag {
  return std::string_view(one.key) < std::string_view(two.key);
}

void set(const Row &row, const String *value) {
  if (value != nullptr && row.set(NONE, *value)) return;
  static_cast<void>(row.set(NONE, row.first));
}

}  // namespace

auto PIXELS::SESSION::VALUES::offer(const Row &row) -> Flag {
  Vector<Row> &rows = ::filed();
  rows.insert(std::ranges::upper_bound(rows, row, ::before), row);
  return true;
}

auto PIXELS::SESSION::VALUES::place() -> String {
  const String folder = PLACES::GET::state();
  return folder.empty() ? folder : folder + "/" + FILE;
}

void PIXELS::SESSION::VALUES::read() {
  Vector<Byte> bytes;
  if (!place().empty()) static_cast<void>(DISK::read(place(), bytes, MOST));
  const Lines lines = SESSION::read(bytes);
  known() = {};
  for (const Row &row : ::filed()) {
    if (row.whose != SETTING) continue;
    ::set(row, value(lines, row.key));
    known().values[row.key] = row.get(NONE);
  }
}

void PIXELS::SESSION::VALUES::first(const Vector<String> &keys) {
  for (const Row &row : ::filed()) {
    if (std::ranges::find(keys, String(row.key)) == keys.end()) continue;
    ::set(row, nullptr);
    if (row.whose == SETTING) known().reset.push_back(row.key);
  }
}

auto PIXELS::SESSION::VALUES::GET::rows() -> const Vector<Row> & {
  return ::filed();
}

auto PIXELS::SESSION::VALUES::GET::row(const String &key) -> const Row * {
  const auto at = std::ranges::find(::filed(), key, &Row::key);
  return at == ::filed().end() ? nullptr : &*at;
}

auto PIXELS::SESSION::VALUES::GET::settled() -> Flag {
  return std::ranges::all_of(::filed(), [](const Row &row) {
    return row.whose != SETTING || row.get(NONE) == row.first;
  });
}
