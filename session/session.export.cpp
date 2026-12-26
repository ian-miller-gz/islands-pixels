// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <utility>

#include "../work.hpp"
#include "session.export.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::EXPORT;

using Clock = std::chrono::steady_clock;

constexpr std::chrono::milliseconds SPELL{100};

void spelled(Making &making) {
  const auto until = Clock::now() + ::SPELL;
  while (!making.ended && Clock::now() < until) making.ended = turn(making);
}

void landed(const Held &making) {
  std::erase(standing().making, making);
  Sent *one = sent(making->document);
  if (making->answer == FILING::DONE && one != nullptr) {
    one->last = making->last;
    std::erase_if(
      one->wrote, [&](const Wrote &other) { return other.own == making->own; });
    one->wrote.push_back({making->own, making->stand});
  }
  FILING::land(
    {FILING::EXPORTED, making->answer, making->document, making->last.path,
     making->last.scale});
}

void asked(const Held &making) {
  WORK::SAVES::ask(
    {.turn = [making] { return ::spelled(*making), true; },
     .land = [making] { (making->ended ? ::landed : ::asked)(making); },
     .drop = nullptr});
}

}  // namespace

void PIXELS::SESSION::EXPORT::write(
  Whole document, const String &path, Whole scale, Flag replace) {
  const Sent *one = sent(document);
  if (one == nullptr || EXPORT::making(document)) return;
  const auto making = std::make_shared<Making>();
  making->document = document;
  making->picture = DOCUMENTS::GET::picture(document);
  making->last = {
    FILING::ended(path, FILING::PNG),
    std::clamp(
      scale, Whole{1}, PIXELS::EXPORT::PNG::most(making->picture.size))};
  making->own = DISK::followed(making->last.path);
  making->replace = replace;
  making->wrote = one->wrote;
  standing().making.push_back(making);
  FILING::begin(FILING::EXPORTED);
  ::asked(making);
}

void PIXELS::SESSION::EXPORT::halt(Whole document) {
  if (const Held one = EXPORT::making(document)) one->halted = true;
}
