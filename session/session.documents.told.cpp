// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <utility>

#include "session.documents.internal.hpp"

namespace {
using namespace PIXELS::SESSION::DOCUMENTS;

auto filed() -> Vector<Hearer> & {
  static Vector<Hearer> rows;
  return rows;
}

auto place(const Hearer &hearer) {
  return std::pair(!hearer.first, std::string_view(hearer.name));
}

}  // namespace

auto PIXELS::SESSION::DOCUMENTS::offer(const Hearer &hearer) -> Flag {
  Vector<Hearer> &rows = ::filed();
  rows.insert(
    std::ranges::upper_bound(rows, ::place(hearer), {}, ::place), hearer);
  return true;
}

auto PIXELS::SESSION::DOCUMENTS::hearers() -> const Vector<Hearer> & {
  return ::filed();
}
