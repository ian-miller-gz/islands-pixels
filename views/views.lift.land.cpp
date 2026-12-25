// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "../work.hpp"
#include "views.lift.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LIFT::held;
using Work = std::shared_ptr<TOOLS::MOVE::Work>;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MOVE = TOOLS::MOVE;

constexpr STRING::Hot NOTE = "note.moving";

void lifted(const Work &work) {
  LIFT::Held &now = held();
  now.work = nullptr;
  now.shown = MOVE::done(*work).after;
  now.lifted = now.picked = now.stale = true;
}

auto job(const Work &work) -> WORK::Job {
  return {
    .turn = [work] { return MOVE::turn(*work, LIFT::LIVE); },
    .land =
      [work] {
        if (held().work == work) ::lifted(work);
      },
    .drop =
      [work] {
        if (held().work != work) return;
        held().work = nullptr;
        static_cast<void>(LIFT::drop());
      }};
}

}  // namespace

void PIXELS::VIEWS::LIFT::lift() {
  Held &now = held();
  now.lifted = now.before.piece && !now.lift.copy;
  if (now.lifted || now.lift.outline) return;
  const auto work =
    std::make_shared<MOVE::Work>(MOVE::begin(now.before, now.lift));
  if (MOVE::cost(*work) <= LIVE) {
    while (!MOVE::turn(*work, LIVE)) continue;
    return ::lifted(work);
  }
  now.work = work;
  static_cast<void>(WORK::ACTS::ask({now.document, ::NOTE, ::job(work)}));
}

void PIXELS::VIEWS::LIFT::halt(const Held &last) {
  if (last.work) static_cast<void>(WORK::ACTS::halt(last.document));
}

void PIXELS::VIEWS::LIFT::place() {
  Held &now = held();
  if (!now.lifted || !std::exchange(now.stale, false)) return;
  now.shown = MOVE::placed(now.shown, now.lying);
}

void PIXELS::VIEWS::LIFT::finish() {
  Held &now = held();
  now.landed = true;
  if (!now.picked && MOVE::alike(now.lying, now.first)) return;
  static_cast<void>(DOCUMENTS::apply(
    now.document, now.lift.outline
                    ? MOVE::outlined(now.before, now.lying)
                    : PICTURE::edit(PICTURE::PIECED, now.before, now.shown)));
}
