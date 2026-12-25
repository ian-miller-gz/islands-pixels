// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "session.convert.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::CONVERT;
namespace STAGES = PIXELS::CONVERT::STAGES;

void made(STAGES::Work &work) {
  Bench &one = bench();
  if (one.running.source != one.image.number) return;
  one.kept = STAGES::kept(work);
  one.result = std::make_shared<const STAGES::Result>(STAGES::done(work));
  ++one.results;
  if (GET::fresh()) one.seconds = DISK::GET::clock() - one.since;
}

void halted(const STAGES::Work &work) {
  if (work.ask.source == bench().image.number)
    bench().kept = STAGES::kept(work);
}

auto shared(Whole parts, const PIXELS::CONVERT::Part &part) -> Flag {
  return WORK::share(bench().desk, parts, part);
}

void converted() {
  Bench &one = bench();
  one.running = *one.wanted;
  const auto work = std::make_shared<STAGES::Work>(
    STAGES::begin(one.image.source, one.running, one.kept, ::shared));
  hand(
    CONVERTS, {.turn = [work] { return STAGES::turn(*work); },
               .land = [work] { ::made(*work); },
               .drop = [work] { ::halted(*work); }});
}

}  // namespace

void PIXELS::SESSION::CONVERT::hand(Task task, WORK::Job job) {
  Bench &one = bench();
  one.task = task;
  const auto idle = [](std::function<void()> act) {
    return [act = std::move(act)] {
      bench().task = IDLE;
      if (act) act();
    };
  };
  WORK::ask(
    one.desk, {std::move(job.turn), idle(std::move(job.land)),
               idle(std::move(job.drop))});
}

void PIXELS::SESSION::CONVERT::landed(Image image, Reading reading) {
  Bench &one = bench();
  if (reading == READY) {
    let();
    image.number = ++one.images;
    one.image = std::move(image);
  }
  one.reading = one.coming ? READING : reading;
}

void PIXELS::SESSION::CONVERT::begin() {
  Bench &one = bench();
  if (one.coming) {
    hand(READS, *std::exchange(one.coming, std::nullopt));
  } else if (one.wanted && !GET::fresh()) {
    ::converted();
  } else if (one.wanted && one.creating) {
    created();
  }
}
