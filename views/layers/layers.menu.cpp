// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole FIRST = 10;

struct Asked {
  Whole document = 0, layer = 0;
};
Asked asked;

auto able() -> Flag { return PIECE::GET::idle(::asked.document); }

void renamed() { LAYERS::rename(::asked.document, ::asked.layer); }

const Flag filed = MENU::offer(
  {.menu = LAYERS::ROW,
   .id = "layer.rename",
   .rank = ::FIRST,
   .act = ::renamed,
   .able = ::able,
   .key = "Rename"});

}  // namespace

void PIXELS::VIEWS::LAYERS::menus() {
  const GUI::Handle page = GET::page();
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  if (!ask.asked) return;
  const Whole place = part(page, String(ask.target)).place;
  if (place == NONE) return;
  const Whole layer =
    PICTURE::STACK::layer(shown(), GUI::GET::first(page, LIST) + place);
  if (layer == 0) return;
  ::asked = {DOCUMENTS::GET::front(), layer};
  aim(::asked.document, layer);
  MENU::raise(ROW, {PAGE, GET::seat(place).c_str()});
}
