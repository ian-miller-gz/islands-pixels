// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/graphics/windows.hpp>
#include <metrics.hpp>

#include "views.ants.hpp"
#include "views.dress.hpp"
#include "views.face.sheets.hpp"
#include "views.frame.hpp"
#include "views.hearing.hpp"
#include "views.marks.hpp"
#include "views.plate.hpp"
#include "views.stages.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot BASE = "pixels", GROUND = "sheet";
constexpr Float MOST = 0.1f;

void drawn() {
  const METRICS::Scope span("pixels.draw");
  GFX::Pass pass = {
    .clear = GUI::GET::style(FACE::GET::page(::BASE), ::GROUND).color,
    .viewport = GFX::WINDOWS::MAIN::viewport()};
  STAGES::lay(pass);
  FACE::draw(pass);
  GFX::PASSES::submit(std::move(pass));
}

}  // namespace

auto PIXELS::VIEWS::open(STRING::Hot assets) -> Status {
  GUI::wary(true);
  GUI::level(true);
  MARKS::bind();
  DRESS::open();
  return FACE::open(assets);
}

void PIXELS::VIEWS::frame() {
  FACE::turn();
  STAGES::run(HEAD);
  FACE::place();
  HEARING::hear();
  STAGES::run(TURN);
  FACE::place();
  ::drawn();
  STAGES::run(AFTER);
  FACE::leave();
}

void PIXELS::VIEWS::close() {
  HEARING::take();
  ANTS::close();
  SURFACE::close();
  PLATE::close();
  TEXTURE::close();
  FACE::close();
}

auto PIXELS::VIEWS::GET::seconds() -> Float {
  return std::min(CLOCK::GET::delta(), ::MOST);
}
