// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "work.worker.hpp"

namespace {
using namespace PIXELS;

void turned(WORK::Desk &desk, Whole first) {
  for (Whole at = first; at < desk.parts; at += desk.hands.size() + 1)
    while (!desk.halted.load() && !(*desk.part)(at)) continue;
}

void help(const THREADS::Token &token, WORK::Desk &desk, Whole place) {
  WORK::Hand &hand = desk.hands[place];
  while (true) {
    hand.asked.acquire();
    if (token.stop_requested()) return;
    ::turned(desk, place + 1);
    hand.made.release();
  }
}

void ask(WORK::Desk &desk, Whole place) {
  WORK::Hand &hand = desk.hands[place];
  if (!hand.worker.joinable())
    hand.worker = THREADS::Worker([&desk, place](const THREADS::Token &token) {
      ::help(token, desk, place);
    });
  hand.asked.release();
}

}  // namespace

auto PIXELS::WORK::share(Desk &desk, Whole parts, const Part &part) -> Flag {
  if (!desk.threaded) {
    Flag made = true;
    for (Whole at = 0; at < parts; ++at) made = part(at) && made;
    return made;
  }
  desk.part = &part;
  desk.parts = parts;
  const Whole hands = std::min(std::max<Whole>(parts, 1) - 1, HANDS);
  for (Whole at = 0; at < hands; ++at) ::ask(desk, at);
  ::turned(desk, 0);
  for (Whole at = 0; at < hands; ++at) desk.hands[at].made.acquire();
  return !desk.halted.load();
}

void PIXELS::WORK::rest(Desk &desk) {
  for (Hand &hand : desk.hands) {
    if (!hand.worker.joinable()) continue;
    hand.worker.request_stop();
    hand.asked.release();
    hand.worker.join();
    hand.worker = {};
  }
}
