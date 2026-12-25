// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../disk.hpp"
#include "../palette.hpp"

namespace PIXELS::SESSION::SHELF {

struct Entry {
  String file;
  PALETTE::Palette palette;
};

enum Answer { DONE, SAME, STANDS, ALIEN, FAILED };

enum Way { ASKING, REPLACING, BESIDE };

struct Told {
  Answer answer = DONE;
  DISK::Answer disk = DISK::DONE;
  PALETTE::Palette palette;
  Whole passed = 0, left = 0;
};
using Then = std::function<void(const Told &told)>;

void read();

void keep(const PALETTE::Palette &palette, Way way, Then then);

void rename(const String &file, const String &name, Then then);

void remove(const String &file, Then then);

void fetch(const String &path, Then then);

void write(
  const String &path, const PALETTE::Palette &palette, Flag replace, Then then);

namespace GET {

auto entries() -> const Vector<Entry> &;

auto ready() -> Flag;

auto kept() -> Flag;

auto turns() -> Whole;

auto waiting() -> Whole;

auto seconds() -> Float;

}  // namespace GET

}  // namespace PIXELS::SESSION::SHELF
