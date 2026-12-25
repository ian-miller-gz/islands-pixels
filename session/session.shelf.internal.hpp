// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "session.shelf.hpp"

namespace PIXELS::SESSION::SHELF {

struct Kept {
  String folder;
  Vector<Entry> entries;
  Flag read = false;
};

void ask(std::function<Told(Kept &kept)> act, Then then, Flag anew = false);

void read(Kept &kept);
auto keep(Kept &kept, const PALETTE::Palette &palette, Way way) -> Told;
auto rename(Kept &kept, const String &file, const String &name) -> Told;
auto remove(Kept &kept, const String &file) -> Told;
auto fetch(Kept &kept, const String &path) -> Told;
auto write(const String &path, const PALETTE::Palette &palette, Flag replace)
  -> Told;

auto placed(const Kept &kept, const String &file) -> String;

auto lay(const Kept &kept, const String &file, const String &text)
  -> DISK::Answer;

auto fresh(const Kept &kept, const String &name, const String &own = {})
  -> String;

void sort(Kept &kept);

auto names(const Vector<Entry> &entries) -> Vector<String>;

auto bytes(const String &text) -> Vector<Byte>;

}  // namespace PIXELS::SESSION::SHELF
