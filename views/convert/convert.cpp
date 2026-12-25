// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.hpp"
#include "convert.panes.hpp"

#include <utility>

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;

constexpr STRING::Hot TITLES[] = {"convert.import", "convert.reduce"};

Whole image = 0;

void opened() {
  SESSION::SHELF::read();
  RAISED::title(::TITLES[door()]);
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  chosen();
  const Whole number = MAKER::GET::image().number;
  if (std::exchange(::image, number) != number && number != 0) begin();
  tried();
  VIEWS::CONVERT::size(page);
  colours(page);
  VIEWS::CONVERT::dither(page);
  shelf(page);
  if (number != 0) MAKER::ask(asked(), GUI::GET::held(page));
  GUI::set(page, "convert.image", GUI::Visibility{door() == IMPORT});
  panes(page);
  create(page);
}

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  static const KEYS::Row OUT = {.chord = {.code = INPUT::KEYS::ESCAPE}};
  const GUI::Handle page = RAISED::GET::page();
  const Flag bare = GUI::GET::editing(page).empty();
  return KEYS::met(OUT, struck) && bare && shut(page) ? HEARING::TAKEN
                                                      : HEARING::PASSED;
}

auto left(RAISED::Leaving) -> Flag {
  static_cast<void>(shut(RAISED::GET::page()));
  forget();
  release();
  VIEWS::CONVERT::close();
  MAKER::drop();
  return true;
}

const Flag filed = RAISED::offer(
  {.name = NAME,
   .panel = "convert.window",
   .title = "convert.import",
   .first = "convert.width",
   .call = CREATE,
   .hear = ::heard,
   .opened = ::opened,
   .turn = ::turned,
   .under = VIEWS::CONVERT::lay,
   .leaving = ::left});

}  // namespace
