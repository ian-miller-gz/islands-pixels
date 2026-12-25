// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.conversion.hpp"

#include "../disk.hpp"
#include "../text.hpp"
#include "views.foot.hpp"
#include "views.frame.hpp"
#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace MAKER = SESSION::CONVERT;

constexpr STRING::Hot NAME = "conversion";
constexpr STRING::Hot LARGER = "note.larger", UNNAMED = "picture.untitled";
constexpr STRING::Hot GIVEN = "swatches.given";

constexpr STRING::Hot REFUSALS[] = {
  "", "no picture", "larger than the picture", "another is being made"};

CONVERSION::Told last;
Float since = 0.0f;

void turned() {
  if (!::last.working) return;
  ::last.working = MAKER::GET::working();
  ++::last.frames;
  ::last.seconds = DISK::GET::clock() - ::since;
}

auto answered(MAKER::Answer answer) -> String {
  if (answer == MAKER::LARGER) FOOT::note(FOOT::TOLD, ::LARGER);
  if (answer == MAKER::TAKEN) {
    ::last = {.working = true};
    ::since = DISK::GET::clock();
  }
  return ::REFUSALS[answer];
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = HEAD, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{.name = ::NAME, .rank = STEPS::BESIDE, .escape = MAKER::halt});

}  // namespace

auto PIXELS::VIEWS::CONVERSION::begin(
  const PIXELS::CONVERT::REDUCE::Choice &choice) -> String {
  return ::answered(
    MAKER::reduce(
      SESSION::DOCUMENTS::GET::front(), choice, PIXELS::TEXT::get(::UNNAMED)));
}

auto PIXELS::VIEWS::CONVERSION::begin(MAKER::Wanted wanted) -> String {
  wanted.palette.name = PIXELS::TEXT::get(::GIVEN);
  return ::answered(
    MAKER::quantize(
      SESSION::DOCUMENTS::GET::front(), wanted, PIXELS::TEXT::get(::UNNAMED)));
}

auto PIXELS::VIEWS::CONVERSION::GET::told() -> const Told & { return ::last; }
