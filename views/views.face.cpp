// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>
#include <string_view>
#include <tuple>

#include "views.face.sheets.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using FACE::Sheet;

auto filed() -> Vector<FACE::Stay> & {
  static Vector<FACE::Stay> rows;
  return rows;
}

auto listed() -> Vector<FACE::Page> & {
  static Vector<FACE::Page> rows;
  return rows;
}

auto before(const FACE::Page &one, const FACE::Page &other) -> Flag {
  return std::tuple(one.rank, std::string_view(one.name)) <
         std::tuple(other.rank, std::string_view(other.name));
}

}  // namespace

auto PIXELS::VIEWS::FACE::sheets() -> Vector<Sheet> & {
  static Vector<Sheet> rows;
  return rows;
}

auto PIXELS::VIEWS::FACE::sheet(STRING::Hot name) -> Sheet * {
  const auto at = std::ranges::find_if(sheets(), [&](const Sheet &one) {
    return std::string_view(one.page.name) == name;
  });
  return at == sheets().end() ? nullptr : &*at;
}

auto PIXELS::VIEWS::FACE::stays() -> const Vector<Stay> & { return ::filed(); }

auto PIXELS::VIEWS::FACE::offer(const Page &page) -> Flag {
  Vector<Page> &pages = ::listed();
  const auto at = std::ranges::upper_bound(pages, page, ::before);
  const auto place = at - pages.begin();
  pages.insert(at, page);
  sheets().insert(sheets().begin() + place, Sheet{.page = page});
  return true;
}

auto PIXELS::VIEWS::FACE::offer(const Stay &stay) -> Flag {
  ::filed().push_back(stay);
  std::ranges::sort(
    ::filed(), {}, [](const Stay &one) { return std::string_view(one.name); });
  return true;
}

void PIXELS::VIEWS::FACE::give(STRING::Hot name, const Vector<Byte> &bytes) {
  Sheet *given = sheet(name);
  if (given == nullptr) return;
  given->given = true;
  given->bytes = bytes;
  load(*given);
}

void PIXELS::VIEWS::FACE::take(STRING::Hot name) {
  Sheet *taken = sheet(name);
  if (taken == nullptr || !taken->given) return;
  taken->given = false;
  load(*taken);
}

auto PIXELS::VIEWS::FACE::GET::page(STRING::Hot name) -> GUI::Handle {
  const Sheet *named = sheet(name);
  return named == nullptr ? GUI::NONE : named->handle;
}

auto PIXELS::VIEWS::FACE::GET::pages() -> const Vector<Page> & {
  return ::listed();
}
