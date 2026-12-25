// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.draft.internal.hpp"

#include <utility>

#include "../session.hpp"
#include "../work.hpp"
#include "split/split.hpp"
#include "views.frame.hpp"
#include "views.surface.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using DRAFT::Standing;
using DRAFT::state;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole LAID = 110;

void turned() {
  Standing &now = state();
  if (!now.draft || now.handed) return;
  const PICTURE::Window seen = VIEWPORT::whole(
    VIEWPORTS::GET::window(SPLIT::GET::focus()), now.draft->before.size);
  DRAFT::laid(TOOLS::DRAFT::turn(*now.draft, now.share, seen).size());
  static_cast<void>(SURFACE::show(now.document, DRAFT::NAME, now.draft->drawn));
  if (now.landing) DRAFT::finish();
}

void told(const DOCUMENTS::Told &told) {
  const Standing &now = state();
  if (told.document == now.document && !now.landed) DRAFT::drop();
}

void closed(Whole document) {
  if (document == state().document) DRAFT::drop();
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = DRAFT::NAME, .stage = TURN, .rank = ::LAID, .turn = ::turned}) &&
  DOCUMENTS::offer({.name = DRAFT::NAME, .told = ::told, .closed = ::closed});

}  // namespace

auto PIXELS::VIEWS::DRAFT::state() -> Standing & {
  static Standing one;
  return one;
}

auto PIXELS::VIEWS::DRAFT::open(
  Whole document, const TOOLS::Ink &ink, Whole share) -> Answer {
  if (!DOCUMENTS::GET::stands(document)) return REFUSED;
  if (GET::standing() || *SURFACE::GET::trial(document) != '\0') return WAIT;
  if (WORK::ACTS::GET::busy(document) || !DOCUMENTS::ready(document))
    return WAIT;
  if (!DOCUMENTS::free(document)) return REFUSED;
  state() = {
    .document = document,
    .draft = std::make_shared<TOOLS::DRAFT::Draft>(
      TOOLS::DRAFT::begin(DOCUMENTS::GET::picture(document), ink)),
    .share = share};
  return OPEN;
}

void PIXELS::VIEWS::DRAFT::cover(
  const PICTURE::Mask &mask, const Vector<Whole> &touched) {
  if (state().draft && !state().landing)
    TOOLS::DRAFT::cover(*state().draft, mask, touched);
}

void PIXELS::VIEWS::DRAFT::grade(const TOOLS::GRADIENT::Ramp &ramp) {
  if (state().draft && !state().landing)
    TOOLS::DRAFT::grade(*state().draft, ramp);
}

void PIXELS::VIEWS::DRAFT::land() { state().landing = GET::standing(); }

void PIXELS::VIEWS::DRAFT::drop() {
  if (!GET::standing()) return;
  const Standing last = std::exchange(state(), {});
  SURFACE::back(last.document, NAME);
  if (last.handed) static_cast<void>(WORK::ACTS::halt(last.document));
  ended(0);
}

auto PIXELS::VIEWS::DRAFT::GET::standing() -> Flag {
  return state().draft != nullptr;
}

auto PIXELS::VIEWS::DRAFT::GET::owed() -> Whole {
  const Standing &now = state();
  if (!now.draft) return 0;
  return now.handed ? now.owed : TOOLS::DRAFT::owed(*now.draft);
}
