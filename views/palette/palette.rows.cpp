// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "palette.cells.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWS::PALETTE::Shown;
namespace SWATCHES = PIXELS::PALETTE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

Shown last;
Map<Whole, Whole> firsts;

const Flag filed =
  DOCUMENTS::offer({.name = "palette.rows", .closed = [](Whole document) {
                      ::firsts.erase(document);
                    }});

auto lines(Whole swatches) -> Whole {
  return (swatches + SWATCHES::ACROSS - 1) / SWATCHES::ACROSS;
}

void scrolled(const Shown &now) {
  const Flag same = now.page == ::last.page &&
                    now.generation == ::last.generation &&
                    now.document == ::last.document;
  if (!same)
    GUI::set(
      now.page, VIEWS::PALETTE::LIST, GUI::Scroll{::firsts[now.document]});
  else if (now.first != ::last.first && !VIEWS::PALETTE::carries())
    VIEWS::PALETTE::reveal(now.document, now.first);
}

}  // namespace

void PIXELS::VIEWS::PALETTE::reveal(Whole document, Whole swatch) {
  const GUI::Handle page = GET::page();
  const Whole window = GUI::GET::window(page, LIST);
  if (document != DOCUMENTS::GET::front() || swatch == NONE || window == 0)
    return;
  const Whole row = swatch / SWATCHES::ACROSS;
  const Whole least = row + 1 > window ? row + 1 - window : 0;
  const Whole first = GUI::GET::first(page, LIST);
  GUI::set(page, LIST, GUI::Rows{::lines(shown().swatches.size())});
  GUI::set(page, LIST, GUI::Scroll{std::clamp(first, least, row)});
}

void PIXELS::VIEWS::PALETTE::rows() {
  const GUI::Handle page = GET::page();
  const Whole document = DOCUMENTS::GET::front();
  GUI::set(page, LIST, GUI::Rows{::lines(shown().swatches.size())});
  Shown now = {
    .page = page,
    .generation = GUI::GET::generation(page),
    .document = document,
    .first = GET::aimed(document),
    .second = GET::aimed(document, SECOND),
    .lifted = lifted(),
    .carried = carries()};
  if (now.first != NONE) aim(document, now.first);
  ::scrolled(now);
  now.top = GUI::GET::first(page, LIST);
  now.window = GUI::GET::window(page, LIST);
  if (document != 0) ::firsts[document] = now.top;
  now.palette = COLOUR::GET::worn(document);
  if (now == ::last) return;
  if (!written(now)) now.window = NONE;
  ::last = std::move(now);
}
