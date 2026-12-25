// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.order.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

struct Followed {
  GUI::Handle page = GUI::NONE;
  Whole document = 0, layer = 0, first = 0;
};
Followed last;

auto strayed(GUI::Handle page) -> Flag {
  const Vector<GUI::Event> &events = GUI::GET::events(page);
  const auto moved = [](const GUI::Event &event) {
    return event.kind == GUI::Event::SELECTED && event.id == LAYERS::LIST;
  };
  const auto clicked = [page](const GUI::Event &event) {
    return event.kind == GUI::Event::CLICKED &&
           LAYERS::part(page, String(event.id)).place != NONE;
  };
  return std::ranges::any_of(events, moved) &&
         (LAYERS::spent() || std::ranges::none_of(events, clicked));
}

void doubled(GUI::Handle page, const PICTURE::Picture &picture) {
  if (!GUI::GET::activated(page, LAYERS::LIST) || LAYERS::spent()) return;
  const Whole layer =
    PICTURE::STACK::layer(picture, GUI::GET::cursor(page, LAYERS::LIST));
  LAYERS::rename(DOCUMENTS::GET::front(), layer);
}

}  // namespace

void PIXELS::VIEWS::LAYERS::follow(
  GUI::Handle page, const PICTURE::Picture &picture) {
  ::doubled(page, picture);
  if (waits()) return;
  if (carried().layer != 0)
    return void(::last.first = GUI::GET::first(page, LIST));
  const Whole front = DOCUMENTS::GET::front();
  const Whole now = aimed(picture);
  const Whole row = PICTURE::STACK::row(picture, now);
  const Flag strayed = ::strayed(page), anew = ::last.page != page;
  const Flag other = anew || ::last.document != front || ::last.layer != now;
  if (other || strayed || GUI::GET::cursor(page, LIST) != row)
    GUI::set(page, LIST, GUI::Cursor{row});
  if (strayed || anew) GUI::set(page, LIST, GUI::Scroll{::last.first});
  ::last = {page, front, now, GUI::GET::first(page, LIST)};
}

void PIXELS::VIEWS::LAYERS::reveal(Whole document, Whole layer) {
  if (document != DOCUMENTS::GET::front()) return;
  const GUI::Handle page = GET::page();
  const Whole row = PICTURE::STACK::row(shown(), layer);
  const Whole first = GUI::GET::first(page, LIST);
  const Whole window = GUI::GET::window(page, LIST);
  if (row == NONE || window == 0) return;
  const Whole least = row + 1 > window ? row + 1 - window : 0;
  GUI::set(page, LIST, GUI::Scroll{std::clamp(first, least, row)});
}
