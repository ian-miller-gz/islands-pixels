// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../session.hpp"
#include "../../views.hpp"
#include "sized.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SELECTION = "sized.selection", CONTENT = "sized.content";
constexpr STRING::Hot APPLY = "sized.apply", NOTHING = "note.undrawn";
constexpr STRING::Hot CALL = "call", REST = "place", IDLE = "idle";

auto selected() -> const PICTURE::Selection & {
  return DOCUMENTS::GET::picture(SIZED::GET::document()).selection;
}

void pressed(GUI::Handle page) {
  const Flag works = SIZED::GET::working();
  if (!works && ::selected() && GUI::GET::clicked(page, ::SELECTION))
    SIZED::select();
  if (!works && GUI::GET::clicked(page, ::CONTENT))
    static_cast<void>(SIZED::trim(SIZED::GET::document()));
  GUI::set(page, ::SELECTION, GUI::Style{::selected() ? ::REST : ::IDLE});
  GUI::set(page, ::APPLY, GUI::Style{works ? ::IDLE : ::CALL});
  if (GUI::GET::clicked(page, ::APPLY)) SIZED::apply();
}

void turned() {
  const Whole document = SIZED::GET::document();
  if (document == 0 || document != REGIONS::GET::document(SPLIT::GET::focus()))
    return RAISED::lower();
  const GUI::Handle page = RAISED::GET::page();
  if (!SIZED::GET::working()) SIZED::cells(page);
  SIZED::places(page);
  ::pressed(page);
}

auto within(GUI::Position at) -> Flag {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    const auto [x, y, w, h] = ROOM::boxed(SPLIT::GET::body(region));
    const Flag holds = at.x >= x && at.y >= y && at.x < x + w && at.y < y + h;
    if (
      holds && PRESS::GET::shown(region) &&
      SIZED::GET::stands(REGIONS::GET::document(region)))
      return true;
  }
  return false;
}

auto left(RAISED::Leaving) -> Flag {
  if (std::string_view(PRESS::GET::taker()) == SIZED::NAME)
    static_cast<void>(PRESS::drop());
  static_cast<void>(SIZED::withdraw());
  static_cast<void>(SIZED::drop());
  return true;
}

const Flag filed = RAISED::offer(
  {.name = SIZED::NAME,
   .panel = "sized.window",
   .title = "sized.size",
   .first = "sized.width",
   .call = ::APPLY,
   .within = ::within,
   .lets = true,
   .turn = ::turned,
   .leaving = ::left});

}  // namespace

void PIXELS::VIEWS::SIZED::select() {
  const PICTURE::Selection &mask = ::selected();
  const Whole document = GET::document();
  stand(
    document,
    mask ? PICTURE::FRAME::framed(PICTURE::box(*mask)) : GET::whole(document));
}

auto PIXELS::VIEWS::SIZED::trim(Whole document) -> Flag {
  Frame frame;
  if (!PICTURE::FRAME::content(DOCUMENTS::GET::picture(document), frame)) {
    FOOT::note(FOOT::TOLD, ::NOTHING);
    return false;
  }
  stand(document, frame);
  return true;
}
