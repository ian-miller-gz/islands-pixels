// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "raised.internal.hpp"

namespace {
using namespace PIXELS::VIEWS;
using ROOM::Box;

auto document(const RAISED::Control &control) -> Box {
  for (const FACE::Page &page : FACE::GET::pages())
    if (std::string_view(page.name) == control.page && *page.panel != '\0')
      return RAISED::box({control.page, page.panel});
  return RAISED::box(control);
}

}  // namespace

void PIXELS::VIEWS::RAISED::hang(Hung &hung, const Control &at, Seat seat) {
  hung.at.page = at.page;
  hung.at.id = at.id;
  hung.at.control = {hung.at.page.c_str(), hung.at.id.c_str()};
  hung.seat = seat;
  hung.box = {};
  hung.born = GUI::GET::polls();
}

void PIXELS::VIEWS::RAISED::hang(Hung &hung, Float wide, Float deep) {
  const Box at =
    hung.seat == COLUMN ? ::document(hung.at.control) : box(hung.at.control);
  const Flag stands = at.w > 0.0f && at.h > 0.0f;
  if (stands || hung.box.w <= 0.0f)
    hung.box = seat(at, wide, deep, room(), stands ? hung.seat : CENTRE);
  else
    hung.box = within({hung.box.x, hung.box.y, wide, deep}, room());
}

auto PIXELS::VIEWS::RAISED::outside(const Hung &hung, const Press &press)
  -> Flag {
  return press.stands && hung.born != GUI::GET::polls() &&
         !holds(hung.box, press.at) && !holds(box(hung.at.control), press.at);
}

auto PIXELS::VIEWS::RAISED::box(const Control &control) -> Box {
  const GUI::Handle page = FACE::GET::page(control.page);
  if (page == GUI::NONE || *control.id == '\0') return {};
  if (!GUI::GET::visibility(page, control.id)) return {};
  const auto at = GUI::GET::origin(page, control.id);
  const auto size = GUI::GET::measured(page, control.id);
  return {at.x, at.y, size.w, size.h};
}

auto PIXELS::VIEWS::RAISED::holds(const Box &box, GUI::Position at) -> Flag {
  return at.x >= box.x && at.x < box.x + box.w && at.y >= box.y &&
         at.y < box.y + box.h;
}
