// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "../work.hpp"
#include "views.frame.hpp"
#include "views.sized.internal.hpp"
#include "views.steps.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
using WORK::ACTS::GET::busy;

Whole waited = 0;

void turned() {
  SIZED::Asked &now = SIZED::asked();
  if (now.document == 0) return;
  ++::waited;
  if (now.work) return;
  if (!DOCUMENTS::GET::stands(now.document)) return void(now = {});
  if (DOCUMENTS::ready(now.document) && !busy(now.document)) SIZED::begin();
}

const Flag filed =
  VIEWS::offer(Turn{.name = "sized.apply", .stage = TURN, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{
      .name = SIZED::NAME,
      .rank = STEPS::ACT,
      .escape = SIZED::withdraw,
      .stands = SIZED::GET::working});

}  // namespace

auto PIXELS::VIEWS::SIZED::asked() -> Asked & {
  static Asked one;
  return one;
}

void PIXELS::VIEWS::SIZED::apply() {
  if (GET::working()) return;
  const Whole document = GET::document();
  if (GET::frame() == GET::whole(document)) return lower();
  asked() = {document, GET::frame(), nullptr};
  ::waited = 0;
}

auto PIXELS::VIEWS::SIZED::withdraw() -> Flag {
  if (!GET::working()) return false;
  const auto [document, frame, work] = std::exchange(asked(), {});
  if (work) static_cast<void>(WORK::ACTS::halt(document));
  return true;
}

auto PIXELS::VIEWS::SIZED::GET::working() -> Flag {
  return asked().document != 0;
}

auto PIXELS::VIEWS::SIZED::GET::waited() -> Whole { return ::waited; }
