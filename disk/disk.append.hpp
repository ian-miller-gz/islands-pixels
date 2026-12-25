// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "disk.handle.hpp"

namespace PIXELS::DISK {

struct File {
  Handle handle = SHUT;
};

auto open(const String &path, File &file) -> Answer;

auto held(const String &path) -> Flag;

auto append(File &file, const Vector<Byte> &bytes) -> Answer;

auto sync(File &file) -> Answer;

auto cut(File &file, Whole size) -> Answer;

void close(File &file);

}  // namespace PIXELS::DISK
