// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.surface.fade.hpp"
#include "views.surface.fade.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SURFACE::Screen;
using SURFACE::FADE::Stand;

auto waits(const Screen &screen, Stand stand, Whole tiles) -> Flag {
  const auto [trial, live] = SURFACE::pace(screen.document);
  return trial && (stand == SURFACE::FADE::READY ||
                   (stand == SURFACE::FADE::MAKING && tiles > live));
}

}  // namespace

auto PIXELS::VIEWS::SURFACE::sourced(
  Whole region, Screen &screen, const Vector<Whole> &view, Whole level)
  -> Source {
  const FADE::Stand stand = FADE::turn(region, screen, view, level);
  const Flag waiting = ::waits(screen, stand, view.size());
  const Flag whole =
    waiting ? laid(screen, view, level) : freshen(screen, view, level);
  if (stand == FADE::READY && !fresh(screen, view, level)) {
    ++told().faded;
    return FADE::source(FADE::sheets()[region], screen);
  }
  if (waiting && !fresh(screen, view, level)) ++told().late;
  return whole ? source(screen, level) : Source{};
}

auto PIXELS::VIEWS::SURFACE::FADE::ready(const Sheet &sheet) -> Flag {
  return sheet.stamp != 0 && sheet.carried == sheet.knots.size();
}

auto PIXELS::VIEWS::SURFACE::GET::fades(Whole document) -> Flag {
  return std::ranges::any_of(FADE::sheets(), [&](const auto &one) {
    return one.second.document == document && FADE::ready(one.second);
  });
}

auto PIXELS::VIEWS::SURFACE::GET::faded() -> Whole { return told().faded; }
