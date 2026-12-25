// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/stroke.hpp>

#include "../../views.hpp"
#include "preview.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GUI::SAC::STROKE::Gesture;

struct Pull {
  Flag stands = false;
  Whole region = 0, document = 0;
  Whole canvas = NONE;
  VIEWPORT::Stand before;
  VIEWPORT::Point to;
};
Pull pull;

void sent(VIEWPORT::Point to) {
  ::pull.to = to;
  const Whole step = VIEWPORTS::GET::standing(::pull.canvas).step;
  VIEWPORTS::stand(::pull.canvas, {step, to, false});
}

void begun(Whole region, const Gesture &gesture) {
  const Whole canvas = PREVIEW::GET::canvas(region);
  const Whole document = REGIONS::GET::document(region);
  if (canvas == NONE || document == 0) return;
  ::pull = {true, region, document, canvas, VIEWPORTS::GET::standing(canvas),
            {}};
  ::sent({gesture.from.at.x, gesture.from.at.y});
}

auto kept() -> Flag {
  return PREVIEW::GET::canvas(::pull.region) == ::pull.canvas &&
         REGIONS::GET::document(::pull.region) == ::pull.document;
}

auto dropped() -> Flag {
  if (!::pull.stands) return false;
  if (::kept()) VIEWPORTS::stand(::pull.canvas, ::pull.before);
  ::pull = {};
  return true;
}

const Flag filed = STEPS::offer(
  STEPS::Step{
    .name = PREVIEW::VIEW,
    .rank = STEPS::PULL,
    .escape = ::dropped,
    .stands = [] { return ::pull.stands; }});

}  // namespace

void PIXELS::VIEWS::PREVIEW::pull(Whole region) {
  const Gesture now = GUI::SAC::STROKE::GET::gesture(SPLIT::GET::page(region));
  if (now.opened && SPLIT::GET::under() == region) ::begun(region, now);
  if (!pulled(region)) return;
  if (!::kept()) return release(region);
  const VIEWPORT::Point to = {now.to.at.x, now.to.at.y};
  if (to != ::pull.to) ::sent(to);
  if (!now.standing) release(region);
}

void PIXELS::VIEWS::PREVIEW::release(Whole region) {
  if (pulled(region)) ::pull = {};
}

auto PIXELS::VIEWS::PREVIEW::pulled(Whole region) -> Flag {
  return ::pull.stands && ::pull.region == region;
}
