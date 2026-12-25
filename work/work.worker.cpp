// SPDX-License-Identifier: AGPL-3.0-or-later
#include "work.worker.hpp"

namespace {
using namespace PIXELS;

void run(const THREADS::Token &token, WORK::Desk &desk) {
  while (true) {
    desk.asked.acquire();
    if (token.stop_requested()) return;
    while (!desk.halted.load() && !desk.job.turn()) continue;
    desk.made.release();
  }
}

}  // namespace

void PIXELS::WORK::hand(Desk &desk) {
  if (!desk.worker.joinable())
    desk.worker = THREADS::Worker(
      [&desk](const THREADS::Token &token) { ::run(token, desk); });
  desk.asked.release();
}

auto PIXELS::WORK::taken(Desk &desk) -> Flag { return desk.made.try_acquire(); }

void PIXELS::WORK::wait(Desk &desk) {
  desk.made.acquire();
  desk.made.release();
}

void PIXELS::WORK::join(Desk &desk) {
  if (desk.worker.joinable()) {
    desk.worker.request_stop();
    desk.asked.release();
    desk.worker.join();
    desk.worker = {};
  }
  rest(desk);
}
