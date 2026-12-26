// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/platform/selection.hpp>

#include "disk.system.hpp"

#if SR_PLATFORM != SR_WINDOWS
#include <algorithm>
#include <cerrno>

#include <unistd.h>

namespace {
using namespace PIXELS;
using namespace PIXELS::DISK;

constexpr Whole PIECE = Whole{1} << 16;
constexpr Whole HALF = 2;

auto interrupted(ssize_t moved) -> Flag { return moved < 0 && errno == EINTR; }

auto written(Handle handle, const Byte *bytes, Whole count) -> Answer {
  while (count > 0) {
    const ssize_t moved = ::write(handle, bytes, count);
    if (::interrupted(moved)) continue;
    if (moved < 0) return SYSTEM::answered(UNWRITABLE);
    bytes += moved;
    count -= Whole(moved);
  }
  return DONE;
}

}  // namespace

auto PIXELS::DISK::SYSTEM::read(Handle handle, Vector<Byte> &bytes, Whole most)
  -> Answer {
  const Whole last = bytes.size() + most;
  while (bytes.size() < last) {
    const Whole from = bytes.size(), piece = std::min(::PIECE, last - from);
    bytes.resize(from + piece);
    const ssize_t moved = ::read(handle, bytes.data() + from, piece);
    bytes.resize(from + Whole(std::max<ssize_t>(moved, 0)));
    if (::interrupted(moved)) continue;
    if (moved < 0) return answered(UNREADABLE);
    if (moved == 0) return DONE;
  }
  return DONE;
}

auto PIXELS::DISK::SYSTEM::write(Handle handle, const Byte *bytes, Whole count)
  -> Answer {
  if (failing() == WRITE) return UNWRITABLE;
  if (failing() != ROOM) return ::written(handle, bytes, count);
  const Answer half = ::written(handle, bytes, count / ::HALF);
  return half == DONE ? FULL : half;
}
#endif
