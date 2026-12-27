// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <utility>

#include "work.worker.hpp"

namespace {
using namespace PIXELS;

constexpr std::chrono::milliseconds SLICE{4};

Flag held = false;

auto sliced(WORK::Desk &desk) -> Flag {
  const auto until = std::chrono::steady_clock::now() + ::SLICE;
  while (!desk.halted.load())
    if (desk.job.turn())
      return true;
    else if (std::chrono::steady_clock::now() >= until)
      return false;
  return true;
}

void called(const std::function<void()> &act) {
  if (act) act();
}

void ended(WORK::Desk &desk) {
  const WORK::Job job = std::exchange(desk.job, {});
  const Flag halted = desk.halted.exchange(false);
  desk.standing = false;
  ::called(halted ? job.drop : job.land);
}

}  // namespace

auto PIXELS::WORK::create(Flag threaded) -> std::unique_ptr<Desk> {
  return std::make_unique<Desk>(threaded);
}

PIXELS::WORK::Desk::~Desk() { close(*this); }

void PIXELS::WORK::ask(Desk &desk, Job job) {
  static_cast<void>(halt(desk));
  desk.waiting.push_back(std::move(job));
}

auto PIXELS::WORK::halt(Desk &desk) -> Flag {
  const Flag busy = GET::busy(desk);
  if (desk.standing) desk.halted.store(true);
  for (Job &job : desk.waiting) desk.dropped.push_back(std::move(job));
  desk.waiting.clear();
  return busy;
}

void PIXELS::WORK::turn(Desk &desk) {
  const Flag kept = ::held && !desk.halted.load();
  if (desk.standing && !kept && (desk.threaded ? taken(desk) : ::sliced(desk)))
    ::ended(desk);
  for (const Job &job : std::exchange(desk.dropped, {})) ::called(job.drop);
  if (desk.standing || desk.waiting.empty()) return;
  desk.job = std::move(desk.waiting.front());
  desk.waiting.clear();
  desk.standing = true;
  if (desk.threaded) hand(desk);
}

void PIXELS::WORK::settle(Desk &desk) {
  const Flag kept = std::exchange(::held, false);
  if (desk.standing && desk.threaded) wait(desk);
  turn(desk);
  ::held = kept;
}

void PIXELS::WORK::hold(Flag held) { ::held = held; }

void PIXELS::WORK::close(Desk &desk) {
  static_cast<void>(halt(desk));
  if (desk.standing && desk.threaded) wait(desk);
  if (desk.standing) ::ended(desk);
  for (const Job &job : std::exchange(desk.dropped, {})) ::called(job.drop);
  join(desk);
}

auto PIXELS::WORK::GET::busy(const Desk &desk) -> Flag {
  return desk.standing || !desk.waiting.empty();
}
