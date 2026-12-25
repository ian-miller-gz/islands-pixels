// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <iterator>

#include "../../text.hpp"
#include "shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SHELF::Line;
namespace LIBRARY = SESSION::LIBRARY;

constexpr STRING::Hot BUTTON = "shelf.group.";
constexpr STRING::Hot CHOSEN = "selected", REST = "place";
constexpr Whole ALL = 0;

Whole chosen = ALL;

struct Made {
  Vector<Line> lines;
  Whole chosen = NONE, turns = NONE;
};

auto called(Whole button) -> String {
  return PIXELS::TEXT::get(::BUTTON + std::to_string(button));
}

auto made() -> Vector<Line> {
  Vector<Line> lines;
  const Vector<LIBRARY::Offer> &offers = LIBRARY::GET::offers();
  Whole before = LIBRARY::GROUPS;
  for (Whole at = 0; at < offers.size(); ++at) {
    const Whole group = offers[at].group;
    if (::chosen != ALL && group + 1 != ::chosen) continue;
    if (::chosen == ALL && group != before)
      lines.push_back({.head = ::called(group + 1)});
    before = group;
    lines.push_back({.head = {}, .offer = at});
  }
  return lines;
}

}  // namespace

auto PIXELS::VIEWS::SHELF::lines() -> const Vector<Line> & {
  static Made made;
  const Whole turns = LIBRARY::GET::turns();
  if (made.chosen != ::chosen || made.turns != turns)
    made = {::made(), ::chosen, turns};
  return made.lines;
}

void PIXELS::VIEWS::SHELF::groups(GUI::Handle page) {
  const Whole before = ::chosen;
  for (Whole button = 0; button <= LIBRARY::GROUPS; ++button)
    if (GUI::GET::clicked(page, (::BUTTON + std::to_string(button)).c_str()))
      ::chosen = button;
  for (Whole button = 0; button <= LIBRARY::GROUPS; ++button)
    GUI::set(
      page, (::BUTTON + std::to_string(button)).c_str(),
      GUI::Style{button == ::chosen ? ::CHOSEN : ::REST});
  if (before != ::chosen) GUI::set(page, LIST, GUI::Scroll{0});
}
