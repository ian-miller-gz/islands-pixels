// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../disk.hpp"
#include "views.dress.internal.hpp"

namespace {
using namespace PIXELS;
using PIXELS::DRESS::UNKNOWN;

constexpr STRING::Hot SOURCE = "/configs/launcher.yaml";
constexpr Whole MOST = Whole{1} << 20;
constexpr Integer FRESH = 1;

DISK::Stand seen;

auto read(const String &path) -> PIXELS::DRESS::Shade {
  Vector<Byte> bytes;
  if (DISK::read(path, bytes, ::MOST) != DISK::DONE) return UNKNOWN;
  return PIXELS::DRESS::read(String(bytes.begin(), bytes.end()));
}

}  // namespace

auto PIXELS::VIEWS::DRESS::look() -> PIXELS::DRESS::Shade {
  const String path = COMMON::STATE + ::SOURCE;
  const Integer now = DISK::GET::now();
  DISK::Stand stand;
  if (DISK::stand(path, stand) != DISK::DONE) {
    ::seen = {};
    return UNKNOWN;
  }
  if (stand.time == ::seen.time && stand.size == ::seen.size) return UNKNOWN;
  const PIXELS::DRESS::Shade said = ::read(path);
  const Flag settled = said != UNKNOWN && stand.time + ::FRESH < now;
  ::seen = settled ? stand : DISK::Stand{};
  return said;
}
