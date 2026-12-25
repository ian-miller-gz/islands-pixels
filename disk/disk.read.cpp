// SPDX-License-Identifier: AGPL-3.0-or-later
#include <limits>

#include "disk.system.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::DISK;

constexpr Whole ALL = std::numeric_limits<Whole>::max();

auto opened(const String &path, Handle &handle, Stand &found) -> Answer {
  if (const Answer refused = SYSTEM::open(path, SYSTEM::READING, handle))
    return refused;
  const Answer answer = SYSTEM::stand(handle, found);
  if (answer != DONE || !found.folder) return answer;
  return UNREADABLE;
}

}  // namespace

auto PIXELS::DISK::read(const String &path, Vector<Byte> &bytes, Whole most)
  -> Answer {
  bytes.clear();
  Handle handle = SHUT;
  Stand found;
  Answer answer = ::opened(path, handle, found);
  if (answer == DONE && found.size > most) answer = LARGE;
  if (answer == DONE) {
    bytes.reserve(found.size);
    answer = SYSTEM::read(handle, bytes, most == ::ALL ? most : most + 1);
  }
  SYSTEM::close(handle);
  if (answer == DONE && bytes.size() > most) answer = LARGE;
  if (answer != DONE) bytes = {};
  return answer;
}

auto PIXELS::DISK::head(const String &path, Vector<Byte> &bytes, Whole count)
  -> Answer {
  bytes.clear();
  Handle handle = SHUT;
  Stand found;
  Answer answer = ::opened(path, handle, found);
  if (answer == DONE) answer = SYSTEM::read(handle, bytes, count);
  SYSTEM::close(handle);
  return answer;
}
