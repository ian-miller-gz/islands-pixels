// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "split.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SPLIT::View;

auto filed() -> Vector<View> & {
  static Vector<View> rows;
  return rows;
}

auto before(const View &one, const View &other) -> Flag {
  return std::tuple(one.rank, std::string_view(one.name)) <
         std::tuple(other.rank, std::string_view(other.name));
}

}  // namespace

auto PIXELS::VIEWS::SPLIT::offer(const View &view) -> Flag {
  Vector<View> &rows = ::filed();
  rows.insert(std::ranges::upper_bound(rows, view, ::before), view);
  return true;
}

auto PIXELS::VIEWS::SPLIT::views() -> const Vector<View> & { return ::filed(); }

auto PIXELS::VIEWS::SPLIT::view(STRING::Hot name) -> const View * {
  const auto at =
    std::ranges::find(::filed(), std::string_view(name), &View::name);
  return at == ::filed().end() ? nullptr : &*at;
}
