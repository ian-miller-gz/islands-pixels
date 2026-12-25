// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.number.hpp"

#include <algorithm>
#include <cmath>

namespace {

constexpr Whole SHORT = 16, LONG = 128;
constexpr Integer STEPS = 2;

auto valued(GUI::Handle page, STRING::Hot id) -> Integer {
  return Integer(std::lround(GUI::GET::value(page, id)));
}

auto pressed(GUI::Handle page) -> Flag {
  return std::ranges::any_of(
    GUI::GET::events(page),
    [](const GUI::Event &event) { return event.kind == GUI::Event::PRESSED; });
}

auto pulled(GUI::Handle page) -> Flag {
  static Map<GUI::Handle, Whole> last;
  const Whole now = GUI::GET::polls();
  if (GUI::GET::held(page) || ::pressed(page)) last[page] = now;
  const auto found = last.find(page);
  return found != last.end() && now - found->second <= 1;
}

}  // namespace

auto PIXELS::VIEWS::NUMBER::turned(GUI::Handle page, STRING::Hot id) -> Flag {
  const Flag dialled = GUI::GET::dialled(page, id);
  return !::pulled(page) && dialled;
}

auto PIXELS::VIEWS::NUMBER::given(
  GUI::Handle page, STRING::Hot id, Integer standing, Rise rise) -> Integer {
  const String bar = BAR::named(id);
  const Flag turned = NUMBER::turned(page, id);
  if (GUI::GET::committed(page, id))
    return STRING::number<Integer>(
      STRING::trim(String(GUI::GET::text(page, id))), standing);
  if (GUI::GET::dialled(page, bar.c_str()))
    return BAR::number(::valued(page, bar.c_str()), rise);
  return turned ? ::valued(page, id) : standing;
}

void PIXELS::VIEWS::NUMBER::write(GUI::Handle page, const Cell &cell) {
  const auto &[id, value, least, most, rise] = cell;
  GUI::Dial dial = GUI::GET::dial(page, id);
  const Integer end = std::max(most, least + ::STEPS);
  dial.least = Float(least);
  dial.most = Float(end);
  dial.steps = Whole(end - least);
  if (!GUI::GET::held(page)) GUI::set(page, id, dial);
  GUI::set(page, id, GUI::Value{Float(value)});
  if (!GUI::GET::seated(page) || GUI::GET::editing(page) != id)
    GUI::set(page, id, GUI::Text{std::to_string(value)});
  BAR::write(page, cell);
}

void PIXELS::VIEWS::NUMBER::type(
  GUI::Handle page, STRING::Hot id, Integer value) {
  const String number = std::to_string(value);
  GUI::set(page, id, GUI::Text{number});
  GUI::edit(page, id);
  GUI::set(page, id, GUI::Caret{number.size(), 0});
}

auto PIXELS::VIEWS::NUMBER::reached(Whole side, Whole standing) -> Whole {
  return std::max(standing, std::clamp(side, ::SHORT, ::LONG));
}
