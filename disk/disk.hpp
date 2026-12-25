// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::DISK {

enum Answer { DONE, ABSENT, UNREADABLE, UNWRITABLE, FULL, LARGE, HELD, BROKEN };

enum Failure { NOTHING, WRITE, SYNC, ROOM };

struct Stand {
  Whole size = 0;
  Integer time = 0;
  Flag folder = false;
};

auto read(const String &path, Vector<Byte> &bytes, Whole most) -> Answer;

auto head(const String &path, Vector<Byte> &bytes, Whole count) -> Answer;

auto stand(const String &path, Stand &stand) -> Answer;

auto followed(const String &path) -> String;

auto writable(const String &folder) -> Flag;

auto ready(const String &folder) -> Answer;

auto list(const String &folder, const String &ending) -> Vector<String>;

auto rename(const String &from, const String &to) -> Answer;

auto remove(const String &path) -> Answer;

void fail(Failure failure);

namespace GET {

auto now() -> Integer;

auto clock() -> Float;

}  // namespace GET

}  // namespace PIXELS::DISK
