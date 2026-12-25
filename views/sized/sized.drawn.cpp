// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/graphics/text/text.hpp>

#include "../../text.hpp"
#include "../../views.hpp"
#include "sized.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::FRAME::Frame;

constexpr STRING::Hot DIM = "sized.dim", LINE = "sized.line";
constexpr STRING::Hot HANDLE = "sized.handle", SIZE = "canvas.size";
constexpr Whole SEATED = 955;

template <typename Parts>
void seated(GUI::Handle page, STRING::Hot id, const Parts &parts, Float scale) {
  Whole number = 0;
  for (const VIEWPORT::Window &part : parts)
    OUTLINE::seat(page, std::format("{}.{}", id, number++), part, scale);
}

void hidden(GUI::Handle page) {
  OUTLINE::hide(page, ::DIM, VIEWPORT::FRAME::PARTS);
  OUTLINE::hide(page, ::LINE, OUTLINE::RINGED);
  OUTLINE::hide(page, ::HANDLE, VIEWPORT::FRAME::KNOBS);
}

auto windowed(const Frame &frame) -> VIEWPORT::Window {
  const Float x = Float(frame.x), y = Float(frame.y);
  return {{x, y}, {x + Float(frame.w), y + Float(frame.h)}};
}

void drawn(Whole region) {
  const GUI::Handle page = SPLIT::GET::page(region);
  const Whole document = REGIONS::GET::document(region);
  if (!SIZED::GET::stands(document) || !PRESS::GET::shown(region))
    return ::hidden(page);
  const Frame &frame = SIZED::GET::frame();
  const Float scale = VIEWPORT::scale(VIEWPORTS::GET::standing(region).step);
  ::seated(
    page, ::DIM,
    VIEWPORT::FRAME::dimmed(frame, SURFACE::GET::shown(document).size), scale);
  OUTLINE::rings(page, ::LINE, ::windowed(frame), scale);
  ::seated(
    page, ::HANDLE,
    VIEWPORT::FRAME::knobs(frame, GFX::TEXT::GET::scale() / scale), scale);
}

void turned() {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) ::drawn(region);
  if (SIZED::GET::document() == 0) return;
  SIZED::written(RAISED::GET::page());
  const auto &[x, y, w, h] = SIZED::GET::frame();
  FOOT::say(
    FOOT::SIZE,
    PIXELS::TEXT::fill(::SIZE, {std::to_string(w), std::to_string(h)}));
}

const Flag filed = VIEWS::offer(
                     Turn{
                       .name = "sized.drawn",
                       .stage = TURN,
                       .rank = ::SEATED,
                       .turn = ::turned}) &&
                   OUTLINE::TIP::veil(SIZED::GET::stands);

}  // namespace
