// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <ranges>

#include "session.lines.hpp"

namespace {
using namespace PIXELS;
using Row = std::pair<String, String>;

constexpr Char END = '\n', RETURN = '\r', COLON = ':', REMARK = '#';
constexpr STRING::Hot BLANKS = " \t";
constexpr STRING::Hot BETWEEN = ": ";

auto parted(const String &line) -> Row {
  const Whole colon = line.find(::COLON);
  const Flag closed = colon != String::npos &&
                      (colon + 1 == line.size() ||
                       String(::BLANKS).find(line[colon + 1]) != String::npos);
  const Flag headed = !line.empty() && line.front() != ::REMARK &&
                      String(::BLANKS).find(line.front()) == String::npos;
  const String key =
    closed && headed ? STRING::trim(line.substr(0, colon)) : "";
  if (key.empty()) return {"", line};
  return {key, STRING::trim(line.substr(colon + 1))};
}

void put(SESSION::Lines &lines, const String &key, const String &value) {
  Vector<Row> &rows = lines.rows;
  const auto named = [&](const Row &row) { return row.first == key; };
  const auto last = std::ranges::find_if(rows | std::views::reverse, named);
  if (last == rows.rend()) {
    rows.emplace_back(key, value);
    return;
  }
  last->second = value;
  const auto stands = std::prev(last.base());
  rows.erase(std::remove_if(rows.begin(), stands, named), stands);
}

}  // namespace

auto PIXELS::SESSION::read(const Vector<Byte> &bytes) -> Lines {
  Lines lines;
  String text(bytes.begin(), bytes.end());
  if (text.ends_with(::END)) text.pop_back();
  if (bytes.empty()) return lines;
  for (String line : STRING::split(text, ::END)) {
    while (line.ends_with(::RETURN)) line.pop_back();
    lines.rows.push_back(::parted(line));
  }
  return lines;
}

auto PIXELS::SESSION::bytes(const Lines &lines) -> Vector<Byte> {
  Vector<Byte> bytes;
  for (const auto &[key, value] : lines.rows) {
    const String line = key.empty() ? value : key + ::BETWEEN + value;
    bytes.insert(bytes.end(), line.begin(), line.end());
    bytes.push_back(::END);
  }
  return bytes;
}

auto PIXELS::SESSION::value(const Lines &lines, const String &key)
  -> const String * {
  if (key.empty()) return nullptr;
  for (const Row &row : lines.rows | std::views::reverse)
    if (row.first == key) return &row.second;
  return nullptr;
}

auto PIXELS::SESSION::merged(
  const Lines &disk, const Lines &ours, const Vector<String> &changed)
  -> Lines {
  Lines lines = disk;
  for (const String &key : changed)
    if (const String *found = value(ours, key))
      ::put(lines, key, *found);
    else if (!key.empty())
      std::erase_if(
        lines.rows, [&](const Row &row) { return row.first == key; });
  return lines;
}
