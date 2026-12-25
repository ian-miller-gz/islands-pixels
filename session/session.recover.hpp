// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../journal.hpp"

namespace PIXELS::SESSION::RECOVER {

constexpr Integer DAYS = 7;
constexpr Whole ROOM = Whole{1} << 30;
constexpr Whole SIDE = 40;
constexpr Whole PICTURED = Whole{64} << 20;

struct Entry {
  String file, name, path;
  PICTURE::Size size;
  Whole number = 0;
  Whole borne = 0;
  Whole edits = 0;
  Whole bytes = 0;
  Integer time = 0;
  JOURNAL::Cause cause = JOURNAL::OPEN;
  JOURNAL::Health health = JOURNAL::WHOLE;
  Flag owed = false;
  Flag drawn = false;
  Vector<Byte> small;
};

using Then = std::function<void(Flag whole)>;

void look();

void draw(Whole entry);

void take(const String &path, Then then);

void drop(const String &path);

auto open(Whole entry, Then then) -> Flag;

auto waits(const Entry &entry) -> Flag;

auto gone(const Vector<Entry> &entries, Integer now) -> Vector<Whole>;

auto named(const Vector<Entry> &entries) -> Vector<String>;

void rank(Vector<Entry> &entries);

namespace GET {

auto entries() -> const Vector<Entry> &;

auto ready() -> Flag;

auto offered(const String &path) -> Vector<Whole>;

}  // namespace GET

}  // namespace PIXELS::SESSION::RECOVER
