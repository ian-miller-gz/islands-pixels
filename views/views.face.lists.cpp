// SPDX-License-Identifier: AGPL-3.0-or-later
#include <sstream>

#include "../disk.hpp"
#include "views.face.sheets.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot LIST = "list";

auto bytes(const VIEWS::FACE::Sheet &sheet) -> Vector<Byte> {
  if (!sheet.filed) return sheet.bytes;
  Vector<Byte> read;
  static_cast<void>(DISK::read(sheet.source, read, VIEWS::FACE::MOST));
  return read;
}

}  // namespace

auto PIXELS::VIEWS::FACE::GET::lists(STRING::Hot name) -> Vector<String> {
  const Sheet *named = sheet(name);
  if (named == nullptr) return {};
  const Vector<Byte> read = ::bytes(*named);
  std::istringstream lines(String(read.begin(), read.end()));
  Vector<String> ids;
  for (String line; std::getline(lines, line);) {
    std::istringstream parts(line);
    String kind, id;
    parts >> kind >> id;
    if (kind == ::LIST) ids.push_back(id);
  }
  return ids;
}
