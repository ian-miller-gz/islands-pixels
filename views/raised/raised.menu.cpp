// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.menu.hpp"

#include <string_view>

#include "raised.menu.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using MENU::state;

auto again(std::string_view whose, const RAISED::Control &at) -> Flag {
  const RAISED::Control &by = state().hung.at.control;
  return !whose.empty() && whose == state().name &&
         std::string_view(by.page) == at.page &&
         std::string_view(by.id) == at.id;
}

void raised(
  STRING::Hot whose, Vector<MENU::Line> lines, Flag filed,
  const RAISED::Control &at) {
  RAISED::Hung &hung = state().hung;
  const Flag within = std::string_view(at.page) == MENU::PAGE;
  RAISED::close();
  RAISED::hang(hung, within ? hung.at.control : at, RAISED::BESIDE);
  state().name = whose;
  state().filed = filed;
  state().lines = std::move(lines);
  GUI::set(FACE::GET::page(MENU::PAGE), "menu.rows", GUI::Scroll{0});
  MENU::settle();
}

}  // namespace

auto PIXELS::VIEWS::MENU::state() -> Standing & {
  static Standing now;
  return now;
}

void PIXELS::VIEWS::MENU::raise(STRING::Hot menu, const RAISED::Control &at) {
  if (::again(menu, at)) return lower();
  Vector<Line> rows = lines(menu);
  lower();
  if (!rows.empty()) ::raised(menu, std::move(rows), true, at);
}

void PIXELS::VIEWS::MENU::raise(
  STRING::Hot whose, const Vector<Item> &items, const RAISED::Control &at) {
  if (::again(whose, at)) return lower();
  Vector<Line> rows;
  for (const Item &item : items)
    rows.push_back(
      {.text = item.text,
       .able = item.able,
       .ticked = item.ticked,
       .begins = item.begins});
  lower();
  state().answers.erase(whose);
  if (!rows.empty()) ::raised(whose, std::move(rows), false, at);
}

auto PIXELS::VIEWS::MENU::taken(STRING::Hot whose) -> Whole {
  const auto answer = state().answers.extract(whose);
  return answer.empty() ? NONE : answer.mapped();
}

void PIXELS::VIEWS::MENU::lower() {
  state().name = "";
  state().hung.box = {};
  state().lines.clear();
}

auto PIXELS::VIEWS::MENU::GET::standing() -> STRING::Hot {
  return state().name;
}

auto PIXELS::VIEWS::MENU::GET::raiser() -> const RAISED::Control & {
  static const RAISED::Control NOWHERE;
  return *state().name == '\0' ? NOWHERE : state().hung.at.control;
}
