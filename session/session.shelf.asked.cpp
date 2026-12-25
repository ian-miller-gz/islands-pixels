// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "session.shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::SHELF;
}  // namespace

void PIXELS::SESSION::SHELF::read() {
  ask([](Kept &) { return Told{}; }, {}, true);
}

void PIXELS::SESSION::SHELF::keep(
  const PALETTE::Palette &palette, Way way, Then then) {
  ask([=](Kept &kept) { return keep(kept, palette, way); }, std::move(then));
}

void PIXELS::SESSION::SHELF::rename(
  const String &file, const String &name, Then then) {
  ask([=](Kept &kept) { return rename(kept, file, name); }, std::move(then));
}

void PIXELS::SESSION::SHELF::remove(const String &file, Then then) {
  ask([=](Kept &kept) { return remove(kept, file); }, std::move(then));
}

void PIXELS::SESSION::SHELF::fetch(const String &path, Then then) {
  ask([=](Kept &kept) { return fetch(kept, path); }, std::move(then));
}

void PIXELS::SESSION::SHELF::write(
  const String &path, const PALETTE::Palette &palette, Flag replace,
  Then then) {
  ask([=](Kept &) { return write(path, palette, replace); }, std::move(then));
}
