// SPDX-License-Identifier: AGPL-3.0-or-later
#include "file.hpp"

#include <algorithm>

#include "../../work.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr Whole SHOWN = 140;
constexpr Float PATIENT = 0.25f;

struct Kind {
  SESSION::FILING::Kind kind = SESSION::FILING::OPENED;
  STRING::Hot note = "";
};
constexpr Kind KINDS[] = {
  {SESSION::FILING::OPENED, "note.opening"},
  {SESSION::FILING::SAVED, "note.saving"},
  {SESSION::FILING::EXPORTED, "note.exporting"}};

Float since = 0.0f;
Flag noted = false;

void turned() {
  FILING::chosen();
  FILING::landed();
  FILING::working();
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = FILING::NAME, .stage = HEAD, .turn = SESSION::FILING::turn}) &&
  VIEWS::offer(
    Turn{
      .name = FILING::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::FILING::working() {
  const auto *at = std::ranges::find_if(::KINDS, [](const Kind &one) {
    return SESSION::FILING::GET::working(one.kind) > 0;
  });
  const Flag idle = at == std::end(::KINDS) || *WORK::ACTS::GET::note() != '\0';
  ::since = idle ? 0.0f : ::since + VIEWS::GET::seconds();
  const Flag late = ::since >= ::PATIENT;
  if (late) FOOT::note(FOOT::WORKING, at->note);
  if (!late && ::noted) FOOT::lower(FOOT::WORKING);
  ::noted = late;
}
