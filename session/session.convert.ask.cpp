// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "session.convert.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::CONVERT;
namespace STAGES = PIXELS::CONVERT::STAGES;

auto stale() -> Flag {
  const Bench &one = bench();
  const Flag other = !one.wanted || (*one.wanted != one.running && !one.held);
  const Flag idle = one.task == IDLE;
  if (idle || one.coming) return !idle;
  return (one.task == CONVERTS && other) ||
         (one.task == CREATES && !(one.creating && GET::fresh()));
}

}  // namespace

auto PIXELS::SESSION::CONVERT::bench() -> Bench & {
  static Bench bench;
  return bench;
}

void PIXELS::SESSION::CONVERT::ask(STAGES::Ask ask, Flag held) {
  Bench &one = bench();
  one.held = held;
  ask.source = one.image.number;
  if (ask.source == 0 || (one.wanted && *one.wanted == ask)) return;
  if (!one.wanted || GET::fresh()) one.since = DISK::GET::clock();
  one.wanted = std::move(ask);
}

void PIXELS::SESSION::CONVERT::drop() {
  Bench &one = bench();
  one.wanted.reset();
  one.creating = one.created = false;
  if (one.reading != READING) one.reading = one.image.source ? READY : NOTHING;
}

auto PIXELS::SESSION::CONVERT::create(const String &given) -> Flag {
  Bench &one = bench();
  one.given = given;
  one.creating = !one.created;
  return std::exchange(one.created, false);
}

void PIXELS::SESSION::CONVERT::turn() {
  Bench &one = bench();
  WORK::turn(one.desk);
  if (::stale()) static_cast<void>(WORK::halt(one.desk));
  if (one.task != IDLE) return;
  begin();
  WORK::turn(one.desk);
}

void PIXELS::SESSION::CONVERT::close() { WORK::close(bench().desk); }

auto PIXELS::SESSION::CONVERT::GET::image() -> const Image & {
  return bench().image;
}

auto PIXELS::SESSION::CONVERT::GET::reading() -> Reading {
  return bench().reading;
}

auto PIXELS::SESSION::CONVERT::GET::result() -> const STAGES::Result * {
  return bench().result.get();
}

auto PIXELS::SESSION::CONVERT::GET::results() -> Whole {
  return bench().results;
}

auto PIXELS::SESSION::CONVERT::GET::fresh() -> Flag {
  const Bench &one = bench();
  return one.wanted && one.result && one.result->ask == *one.wanted;
}

auto PIXELS::SESSION::CONVERT::GET::seconds() -> Float {
  const Bench &one = bench();
  if (!one.wanted) return 0.0f;
  return fresh() ? one.seconds : DISK::GET::clock() - one.since;
}
