// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>

#include <island/gui/stroke.hpp>

#include "../../session.hpp"
#include "colour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using COLOUR::Subject;

constexpr COLOUR::Kind KINDS[] = {
  COLOUR::SWATCH, COLOUR::FIRST, COLOUR::SECOND};

auto taken(const VIEWS::PALETTE::Press &press) -> Flag {
  if (press.place >= std::size(::KINDS)) return false;
  const COLOUR::Kind kind = ::KINDS[press.place];
  if (kind != COLOUR::SWATCH) return COLOUR::raise({kind}), true;
  if (!press.twice) return false;
  COLOUR::raise({kind, press.document, press.swatch});
  return true;
}

void closed(Whole document) {
  const Subject subject = COLOUR::GET::subject();
  if (!COLOUR::GET::standing() || subject.kind != COLOUR::SWATCH) return;
  if (subject.document != document) return;
  COLOUR::end(false);
  RAISED::lower();
}

const Flag filed =
  VIEWS::PALETTE::offer({.name = COLOUR::NAME, .take = ::taken}) &&
  SESSION::DOCUMENTS::offer({.name = COLOUR::NAME, .closed = ::closed});

}  // namespace

auto PIXELS::VIEWS::COLOUR::within(GUI::Position) -> Flag {
  const Whole region = SPLIT::GET::under();
  if (!PRESS::GET::shown(region)) return false;
  const auto gesture = GUI::SAC::STROKE::GET::gesture(SPLIT::GET::page(region));
  return gesture.opened && PICK::GET::picks(gesture.alt);
}
