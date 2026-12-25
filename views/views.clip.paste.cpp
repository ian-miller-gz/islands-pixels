// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "../session.hpp"
#include "split/split.hpp"
#include "views.clip.hpp"
#include "views.frame.hpp"
#include "views.piece.hpp"
#include "views.press.hpp"
#include "views.preview.hpp"
#include "views.steps.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace CLIPBOARD = SESSION::CLIPBOARD;

constexpr STRING::Hot NAME = "clip.paste";

Whole waiting = 0;

auto seen(PICTURE::Size picture) -> PICTURE::Window {
  const Whole focus = SPLIT::GET::focus();
  const Whole region =
    PRESS::GET::shown(focus) ? focus : PREVIEW::GET::canvas(focus);
  if (region == NONE) return {};
  return VIEWPORT::whole(VIEWPORTS::GET::window(region), picture);
}

void laid(Whole document) {
  const PIECE::Answer answer = PIECE::lay(
    document,
    TOOLS::CLIP::piece(CLIPBOARD::GET::clip(), CLIP::GET::seat(document)));
  ::waiting = answer == PIECE::WAIT ? document : 0;
}

void turned() {
  if (::waiting != 0 && PIECE::GET::idle(::waiting)) ::laid(::waiting);
}

auto withdrawn() -> Flag {
  ::waiting = 0;
  return false;
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::PULL,
      .escape = ::withdrawn,
      .stands = [] { return ::waiting != 0; }}) &&
  DOCUMENTS::offer({.name = ::NAME, .closed = [](Whole document) {
                      if (document == ::waiting) ::waiting = 0;
                    }});

}  // namespace

void PIXELS::VIEWS::CLIP::paste(Whole document) {
  if (!DOCUMENTS::GET::stands(document) || GET::working(document)) return;
  if (CLIPBOARD::GET::held()) ::laid(document);
}

auto PIXELS::VIEWS::CLIP::GET::seat(Whole document) -> PICTURE::Cell {
  const PICTURE::Size size = DOCUMENTS::GET::picture(document).size;
  return TOOLS::CLIP::placed(CLIPBOARD::GET::clip(), size, ::seen(size));
}

auto PIXELS::VIEWS::CLIP::GET::working(Whole document) -> Flag {
  return ::waiting != 0 || !PIECE::GET::idle(document);
}
