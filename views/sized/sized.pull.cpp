// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <string_view>

#include <island/graphics/text/text.hpp>
#include <island/window/backend.hpp>

#include "../../views.hpp"
#include "sized.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace FRAME = PICTURE::FRAME;
using PRESS::Pull;
using VIEWPORT::FRAME::Grip;

constexpr Whole WORN = 956;
constexpr FRAME::Side INSIDE = {};

struct Hold {
  FRAME::Frame before;
  Grip grip;
};
Hold hold;

auto pulls() -> Flag {
  return std::string_view(PRESS::GET::taker()) == SIZED::NAME;
}

auto gripped(Whole region, VIEWPORT::Point at) -> Grip {
  const Whole step = VIEWPORTS::GET::standing(region).step;
  const Float unit = GFX::TEXT::GET::scale() / VIEWPORT::scale(step);
  const Grip grip = VIEWPORT::FRAME::grip(SIZED::GET::frame(), at, unit);
  const Flag whole =
    SIZED::GET::frame() == SIZED::GET::whole(SIZED::GET::document());
  return whole && grip.side == ::INSIDE ? Grip{} : grip;
}

auto wants(const Pull &pull) -> Flag {
  if (!SIZED::GET::stands(pull.document)) return false;
  ::hold = {SIZED::GET::frame(), ::gripped(pull.region, pull.from)};
  return true;
}

void turned(const Pull &pull) {
  if (SIZED::GET::working()) return;
  const auto &[before, grip] = ::hold;
  const Integer x = std::lround(pull.to.x - pull.from.x);
  const Integer y = std::lround(pull.to.y - pull.from.y);
  if (grip.held)
    SIZED::stand(pull.document, FRAME::pulled(before, grip.side, x, y));
  else if (pull.dragged)
    SIZED::stand(
      pull.document, FRAME::drawn(
                       VIEWPORT::FRAME::nearest(pull.from),
                       VIEWPORT::FRAME::nearest(pull.to)));
}

void dropped() {
  if (!SIZED::GET::working())
    SIZED::stand(SIZED::GET::document(), ::hold.before);
}

auto shape(FRAME::Side side) -> Whole {
  if (side.across != 0 && side.down == 0) return WINDOW::ACROSS;
  if (side.across == 0 && side.down != 0) return WINDOW::DOWN;
  return WINDOW::MOVE;
}

void worn() {
  const auto [region, document, at, over] = PRESS::GET::hovered();
  if (!SIZED::GET::stands(document)) return;
  const Flag rests = over && *PRESS::GET::taker() == '\0';
  if (!::pulls() && !rests) return;
  const Grip grip = ::pulls() ? ::hold.grip : ::gripped(region, at);
  if (grip.held) GUI::wear(SPLIT::GET::page(region), ::shape(grip.side));
}

const Flag filed =
  PRESS::offer(
    {.name = SIZED::NAME,
     .rank = PRESS::FRAME,
     .wants = ::wants,
     .turn = ::turned,
     .drop = ::dropped}) &&
  VIEWS::offer(
    Turn{.name = "sized.worn", .stage = TURN, .rank = ::WORN, .turn = ::worn});

}  // namespace
