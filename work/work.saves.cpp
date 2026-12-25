// SPDX-License-Identifier: AGPL-3.0-or-later
#include <deque>
#include <utility>

#include "work.saves.hpp"

namespace {
using namespace PIXELS;

struct Saves {
  std::deque<WORK::Job> waiting;
  WORK::Desk desk{true};
};

auto held() -> Saves & {
  static Saves saves;
  return saves;
}

void begun() {
  Saves &saves = ::held();
  if (WORK::GET::busy(saves.desk) || saves.waiting.empty()) return;
  WORK::ask(saves.desk, std::move(saves.waiting.front()));
  saves.waiting.pop_front();
}

}  // namespace

void PIXELS::WORK::SAVES::ask(Job job) {
  ::held().waiting.push_back(std::move(job));
}

void PIXELS::WORK::SAVES::turn() {
  ::begun();
  WORK::turn(::held().desk);
}

void PIXELS::WORK::SAVES::finish() {
  while (GET::waiting() > 0) {
    ::begun();
    WORK::settle(::held().desk);
  }
  WORK::close(::held().desk);
}

auto PIXELS::WORK::SAVES::GET::waiting() -> Whole {
  return ::held().waiting.size() + (WORK::GET::busy(::held().desk) ? 1 : 0);
}
