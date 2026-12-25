// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.number.hpp"

namespace {

constexpr Integer PLAIN = 8, PARTS = 4;
constexpr Integer STEPS = 2;

}  // namespace

auto PIXELS::VIEWS::NUMBER::BAR::named(STRING::Hot id) -> String {
  return String(id) + ".bar";
}

auto PIXELS::VIEWS::NUMBER::BAR::stands(GUI::Handle page, STRING::Hot id)
  -> Flag {
  return GUI::GET::extent(page, named(id).c_str()).w > 0.0f;
}

auto PIXELS::VIEWS::NUMBER::BAR::number(Integer place, Rise rise) -> Integer {
  if (rise == EVEN || place <= ::PLAIN) return place;
  const Integer over = place - ::PLAIN;
  const Integer doubled = ::PLAIN << (over / ::PARTS);
  return doubled + doubled / ::PARTS * (over % ::PARTS);
}

auto PIXELS::VIEWS::NUMBER::BAR::place(Integer number, Rise rise) -> Integer {
  if (rise == EVEN || number <= ::PLAIN) return number;
  Integer place = ::PLAIN;
  while (BAR::number(place + 1, rise) <= number) ++place;
  return place;
}

void PIXELS::VIEWS::NUMBER::BAR::write(GUI::Handle page, const Cell &cell) {
  if (!stands(page, cell.id)) return;
  const String id = named(cell.id);
  const Integer least = place(cell.least, cell.rise);
  const Integer most = std::max(place(cell.most, cell.rise), least + ::STEPS);
  GUI::Dial dial = GUI::GET::dial(page, id.c_str());
  dial.least = Float(least);
  dial.most = Float(most);
  dial.steps = Whole(most - least);
  if (!GUI::GET::held(page)) GUI::set(page, id.c_str(), dial);
  GUI::set(page, id.c_str(), GUI::Value{Float(place(cell.value, cell.rise))});
}
