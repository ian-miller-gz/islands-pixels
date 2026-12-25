// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "../tools.hpp"
#include "views.outline.tip.internal.hpp"
#include "views.press.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using Asked = auto (*)(Whole document) -> Flag;

auto veils() -> Vector<Asked>& {
  static Vector<Asked> rows;
  return rows;
}

auto pointed(Whole region) -> Flag {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  const Whole rank = PRESS::GET::rank();
  return hover.over && hover.region == region &&
         (rank == NONE || rank == PRESS::TOOL) &&
         std::ranges::none_of(
           ::veils(), [&](Asked asked) { return asked(hover.document); });
}

}  // namespace

auto PIXELS::VIEWS::OUTLINE::TIP::veil(Asked asked) -> Flag {
  ::veils().push_back(asked);
  return true;
}

auto PIXELS::VIEWS::OUTLINE::TIP::wanted(Whole region) -> Drawn {
  const auto asked = ROSTER::GET::hand().tip;
  const ROSTER::Tip tip = asked == nullptr ? ROSTER::Tip{} : asked();
  if (tip.size == 0 || !::pointed(region)) return {};
  return {
    .shown = true,
    .at = TOOLS::BRUSH::seat(PRESS::GET::hovered().at, tip.size),
    .tip = tip,
    .step = VIEWPORTS::GET::standing(region).step};
}
