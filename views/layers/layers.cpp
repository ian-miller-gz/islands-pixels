// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.lit.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole RANK = 20;

auto placed() -> GFX::Viewport { return ROOM::placed(COLUMN::GET::layers()); }

void turned() {
  LAYERS::settle();
  LAYERS::naming();
  LAYERS::presses();
  LAYERS::opacity();
  LAYERS::blends();
  LAYERS::menus();
  LAYERS::adds();
  LAYERS::copies();
  LAYERS::HOLD::lay();
  LAYERS::dimmed();
  LAYERS::rows();
  LAYERS::thumbs();
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = LAYERS::NAME, .stage = TURN, .rank = ::RANK, .turn = ::turned}) &&
  FACE::offer(
    FACE::Page{
      .name = LAYERS::PAGE,
      .layout = LAYERS::PAGE,
      .rank = FACE::LAYERS,
      .place = ::placed,
      .under = LAYERS::thumbed,
      .panel = "layers.panel"});

}  // namespace

auto PIXELS::VIEWS::LAYERS::shown() -> const PICTURE::Picture& {
  return SURFACE::GET::shown(DOCUMENTS::GET::front());
}

auto PIXELS::VIEWS::LAYERS::aimed(const PICTURE::Picture& picture) -> Whole {
  const Whole now = DOCUMENTS::GET::picture(DOCUMENTS::GET::front()).aimed;
  return PICTURE::STACK::row(picture, now) == NONE ? picture.aimed : now;
}

auto PIXELS::VIEWS::LAYERS::GET::page() -> GUI::Handle {
  return FACE::GET::page(PAGE);
}
