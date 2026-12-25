// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <filesystem>
#include <thread>

#include "session.values.write.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;

constexpr Whole TRIES = 40;
constexpr std::chrono::milliseconds PAUSE{5};

auto laid(const VALUES::Change &change) -> DISK::Answer {
  const String own = DISK::followed(change.path);
  const String folder = std::filesystem::path(own).parent_path().string();
  if (const DISK::Answer refused = DISK::ready(folder)) return refused;
  DISK::Beside beside = DISK::begin(own);
  if (beside.answer != DISK::DONE) return beside.answer;
  Vector<Byte> bytes;
  const DISK::Answer found = DISK::read(own, bytes, VALUES::MOST);
  if (found != DISK::DONE && found != DISK::ABSENT) {
    DISK::drop(beside);
    return found;
  }
  Lines lines = merged(read(bytes), change.ours, change.keys);
  if (change.amend) change.amend(lines);
  static_cast<void>(DISK::add(beside, SESSION::bytes(lines)));
  return DISK::done(beside, false);
}

}  // namespace

auto PIXELS::SESSION::VALUES::lay(Change &change) -> Flag {
  change.answer = ::laid(change);
  if (change.answer != DISK::HELD || ++change.tries == ::TRIES) return true;
  std::this_thread::sleep_for(::PAUSE);
  return false;
}
