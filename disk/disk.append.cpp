// SPDX-License-Identifier: AGPL-3.0-or-later
#include "disk.append.hpp"
#include "disk.system.hpp"

auto PIXELS::DISK::open(const String &path, File &file) -> Answer {
  close(file);
  Answer answer = SYSTEM::open(path, SYSTEM::APPENDING, file.handle);
  if (answer == DONE) answer = SYSTEM::lock(file.handle);
  Stand found;
  if (answer == DONE) answer = SYSTEM::stand(file.handle, found);
  if (answer == DONE && found.size == 0) SYSTEM::settle(path);
  if (answer != DONE) close(file);
  return answer;
}

auto PIXELS::DISK::held(const String &path) -> Flag {
  Handle handle = SHUT;
  if (SYSTEM::open(path, SYSTEM::READING, handle) != DONE) return false;
  const Flag held = SYSTEM::lock(handle, true) == HELD;
  SYSTEM::close(handle);
  return held;
}

auto PIXELS::DISK::append(File &file, const Vector<Byte> &bytes) -> Answer {
  if (file.handle == SHUT) return BROKEN;
  return SYSTEM::write(file.handle, bytes.data(), bytes.size());
}

auto PIXELS::DISK::sync(File &file) -> Answer {
  return file.handle == SHUT ? BROKEN : SYSTEM::sync(file.handle);
}

auto PIXELS::DISK::cut(File &file, Whole size) -> Answer {
  return file.handle == SHUT ? BROKEN : SYSTEM::cut(file.handle, size);
}

void PIXELS::DISK::close(File &file) { SYSTEM::close(file.handle); }
