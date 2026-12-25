// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "commands.hpp"

namespace {
using namespace PIXELS;
using COMMANDS::Row;

auto filed() -> Vector<Row> & {
  static Vector<Row> rows;
  return rows;
}

auto place(const Row &row) {
  return std::tuple(std::string_view(row.name), std::string_view(row.term));
}

auto found(const String &name, const String &term) -> const Row * {
  const auto at = std::ranges::find(
    ::filed(), std::tuple(std::string_view(name), std::string_view(term)),
    ::place);
  return at == ::filed().end() ? nullptr : &*at;
}

void dispatched(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const String term = said.size() > 1 ? said[1] : "";
  const Row *row = ::found(said[0], term);
  if (row == nullptr) row = ::found(said[0], "");
  if (row != nullptr) return row->act(session);
  COMMANDS::refused(session, "no " + said[0] + " " + term);
}

}  // namespace

auto PIXELS::COMMANDS::offer(const Row &row) -> Flag {
  Vector<Row> &rows = ::filed();
  rows.insert(std::ranges::upper_bound(rows, ::place(row), {}, ::place), row);
  return true;
}

void PIXELS::COMMANDS::refused(SHELL::Session &session, const String &why) {
  session.print("refused: " + why);
}

auto PIXELS::COMMANDS::table() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> commands = [] {
    Vector<SHELL::Command> names;
    for (const Row &row : ::filed())
      if (names.empty() || std::string_view(names.back().name) != row.name)
        names.push_back({row.name, row.told, ::dispatched});
    return names;
  }();
  return commands;
}
