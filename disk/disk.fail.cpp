// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>

#include <threads/shared.hpp>

#include "disk.system.hpp"

namespace {
using namespace PIXELS;
using Clock = std::chrono::steady_clock;

THREADS::Shared<DISK::Failure> standing{DISK::NOTHING};
const Clock::time_point origin = Clock::now();

}  // namespace

void PIXELS::DISK::fail(Failure failure) { ::standing.store(failure); }

auto PIXELS::DISK::failing() -> Failure { return ::standing.load(); }

auto PIXELS::DISK::GET::now() -> Integer {
  const auto since = std::chrono::system_clock::now().time_since_epoch();
  return Integer(
    std::chrono::duration_cast<std::chrono::seconds>(since).count());
}

auto PIXELS::DISK::GET::clock() -> Float {
  return std::chrono::duration<Float>(Clock::now() - ::origin).count();
}
