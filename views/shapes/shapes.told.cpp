// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../disk.hpp"
#include "../../text.hpp"
#include "shapes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SHAPES::act;

constexpr STRING::Hot SIZE = "canvas.size";
constexpr Whole STOOD = 104;
constexpr Whole LAID = 955;

Float freed = 0.0f;

void stood() {
  if (act().document == 0) return;
  SHAPES::Told told = SHAPES::GET::told();
  if (!told.stands) told.frames = 0;
  told.stands = true;
  told.tool = act().tool;
  told.extent = SHAPES::extent(act());
  if (!act().released) ::freed = DISK::GET::clock();
  SHAPES::tell(told);
}

void counted() {
  SHAPES::Told told = SHAPES::GET::told();
  if (!told.stands) return;
  ++told.frames;
  told.seconds = DISK::GET::clock() - ::freed;
  told.stands = act().document != 0 || DRAFT::GET::standing();
  SHAPES::tell(told);
  if (act().document == 0 || act().released) return;
  FOOT::say(
    FOOT::SIZE,
    PIXELS::TEXT::fill(
      ::SIZE, {std::to_string(told.extent.w), std::to_string(told.extent.h)}));
}

const Flag filed = VIEWS::offer(
                     Turn{
                       .name = "shapes.stood",
                       .stage = TURN,
                       .rank = ::STOOD,
                       .turn = ::stood}) &&
                   VIEWS::offer(
                     Turn{
                       .name = "shapes.counted",
                       .stage = TURN,
                       .rank = ::LAID,
                       .turn = ::counted});

}  // namespace
