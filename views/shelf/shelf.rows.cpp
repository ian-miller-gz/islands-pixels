// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SHELF::Line;
using SHELF::Strip;
namespace LIBRARY = SESSION::LIBRARY;

struct Shown {
  GUI::Handle page = GUI::NONE;
  Whole generation = 0, marked = NONE;
  Vector<Strip> strips;
};
Shown last;

auto sampled(const PIXELS::PALETTE::Palette &palette)
  -> Vector<PIXELS::PALETTE::Colour> {
  const Whole count = palette.swatches.size();
  const Whole room = std::min(count, SHELF::ACROSS);
  Vector<PIXELS::PALETTE::Colour> colours;
  for (Whole at = 0; at < room; ++at)
    colours.push_back(
      PIXELS::PALETTE::colour(palette.swatches[at * count / room]));
  return colours;
}

auto stripped(const Line &line, Whole aimed) -> Strip {
  if (line.offer == NONE) return {.head = line.head};
  const PIXELS::PALETTE::Palette &palette =
    LIBRARY::GET::offers()[line.offer].palette;
  return {
    .head = {},
    .name = palette.name,
    .count = palette.swatches.size(),
    .colours = ::sampled(palette),
    .marked = line.offer == aimed,
    .idle = SESSION::DOCUMENTS::GET::front() == 0};
}

void marked(GUI::Handle page, Whole offer) {
  if (offer == ::last.marked) return;
  ::last.marked = offer;
  const Vector<Line> &lines = SHELF::lines();
  const auto at = std::ranges::find(lines, offer, &Line::offer);
  if (offer != NONE && at != lines.end())
    GUI::set(page, SHELF::LIST, GUI::Cursor{Whole(at - lines.begin())});
}

void begun(GUI::Handle page, Whole window) {
  const Whole generation = GUI::GET::generation(page);
  if (page != ::last.page || generation != ::last.generation)
    ::last = {.page = page, .generation = generation};
  ::last.strips.resize(window);
}

}  // namespace

void PIXELS::VIEWS::SHELF::rows() {
  const GUI::Handle page = RAISED::GET::page();
  const Vector<Line> &lines = SHELF::lines();
  const Whole window = GUI::GET::window(page, LIST), aimed = GET::marked();
  ::begun(page, window);
  GUI::set(page, LIST, GUI::Rows{lines.size()});
  GUI::set(page, EMPTY, GUI::Visibility{lines.empty()});
  ::marked(page, aimed);
  const Whole first = GUI::GET::first(page, LIST);
  for (Whole place = 0; place < window && first + place < lines.size();
       ++place) {
    Strip strip = ::stripped(lines[first + place], aimed);
    if (strip == ::last.strips[place]) continue;
    const String row = String(LIST) + "." + std::to_string(place);
    if (written(page, row, strip)) ::last.strips[place] = std::move(strip);
  }
  CELLS::dim(page, IMPORT, false);
  CELLS::dim(page, EXPORT, !filled());
}
