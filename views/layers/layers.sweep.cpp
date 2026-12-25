// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LAYERS::Press;
using PICTURE::Facts;
using PICTURE::STACK::Change;
namespace HOLD = LAYERS::HOLD;

struct Sweep {
  Flag Facts::*fact = nullptr;
  Flag on = false, alone = false, held = false;
  Float last = 0.0f;
  Vector<Change> changes;
};
Sweep sweep;

auto pictured(const Press &press) -> const PICTURE::Picture & {
  return SESSION::DOCUMENTS::GET::picture(press.document);
}

auto wants(const Press &press) -> Flag {
  return press.cell == LAYERS::EYE || press.cell == LAYERS::LOCK;
}

void begun(const Press &press) {
  const PICTURE::Picture &picture = ::pictured(press);
  const Flag eye = press.cell == LAYERS::EYE;
  ::sweep = {
    .fact = eye ? &Facts::shown : &Facts::locked,
    .alone = eye && press.alt,
    .held = HOLD::take(press.document),
    .last = press.from.y};
  ::sweep.on = !(PICTURE::layer(picture, press.layer).facts.*::sweep.fact);
  if (::sweep.alone && ::sweep.held)
    ::sweep.changes = LAYERS::alone(press.document, picture, press.layer);
}

void passed(const PICTURE::Picture &picture, Whole number) {
  const auto known = std::ranges::find(::sweep.changes, number, &Change::layer);
  if (number == 0 || known != ::sweep.changes.end()) return;
  Facts facts = PICTURE::layer(picture, number).facts;
  facts.*::sweep.fact = ::sweep.on;
  ::sweep.changes.push_back({number, std::move(facts)});
}

void swept(const Press &press) {
  const PICTURE::Picture &picture = ::pictured(press);
  ::passed(picture, press.layer);
  const Float last = std::exchange(::sweep.last, press.at.y);
  const auto [from, to] =
    std::minmax({LAYERS::GET::row(last), LAYERS::GET::row(press.at.y)});
  if (!press.travelled) return;
  for (Whole row = from; row <= to; ++row)
    ::passed(picture, PICTURE::STACK::layer(picture, row));
}

void turned(const Press &press) {
  if (press.opened) ::begun(press);
  if (!::sweep.held || !HOLD::stands()) return;
  if (!::sweep.alone) ::swept(press);
  HOLD::show(::sweep.changes);
  if (press.closed) HOLD::land();
}

void dropped() {
  if (std::exchange(::sweep.held, false)) static_cast<void>(HOLD::drop());
}

const Flag filed = LAYERS::offer(
  {.name = "sweep", .wants = ::wants, .turn = ::turned, .drop = ::dropped});

}  // namespace
