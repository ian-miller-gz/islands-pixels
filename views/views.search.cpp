// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.search.hpp"

#include <algorithm>

#include "views.cells.hpp"
#include "views.face.hpp"
#include "views.number.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SEARCH::Choice;

constexpr STRING::Hot CHOSEN = "selected", REST = "place";
constexpr Integer MOST = TOOLS::FILL::MOST;

auto tolerated(GUI::Handle page, STRING::Hot id, Whole standing) -> Whole {
  const Integer given = NUMBER::given(page, id, Integer(standing));
  const Integer held = std::clamp(given, Integer{0}, ::MOST);
  NUMBER::write(page, {id, held, 0, ::MOST});
  return Whole(held);
}

auto chosen(GUI::Handle page, const SEARCH::Pair &pair, Flag on) -> Flag {
  const Flag ours = FACE::GET::over() == page;
  if (ours && GUI::GET::clicked(page, pair.off)) on = false;
  if (ours && GUI::GET::clicked(page, pair.on)) on = true;
  GUI::set(page, pair.off, GUI::Style{on ? ::REST : ::CHOSEN});
  GUI::set(page, pair.on, GUI::Style{on ? ::CHOSEN : ::REST});
  return on;
}

auto cornered(GUI::Handle page, STRING::Hot id, const Choice &choice) -> Flag {
  const Flag on =
    choice.every ? choice.corners : CELLS::ticked(page, id, choice.corners);
  CELLS::dim(page, id, choice.every);
  CELLS::tick(page, id, on);
  return on;
}

}  // namespace

auto PIXELS::VIEWS::SEARCH::turn(
  GUI::Handle page, const Rows &rows, const Choice &standing) -> Choice {
  Choice choice = standing;
  choice.tolerance = ::tolerated(page, rows.tolerance, choice.tolerance);
  choice.every = ::chosen(page, rows.every, choice.every);
  choice.shown = ::chosen(page, rows.shown, choice.shown);
  choice.corners = ::cornered(page, rows.corners, choice);
  return choice;
}
