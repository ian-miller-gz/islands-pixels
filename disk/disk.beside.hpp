// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "disk.handle.hpp"

namespace PIXELS::DISK {

struct Beside {
  String path;
  Handle handle = SHUT;
  Answer answer = DONE;
};

auto begin(const String &path) -> Beside;

auto add(Beside &beside, const Vector<Byte> &bytes) -> Answer;

auto done(Beside &beside, Flag synced) -> Answer;

void drop(Beside &beside);

auto replace(const String &path, const Vector<Byte> &bytes, Flag synced)
  -> Answer;

}  // namespace PIXELS::DISK
