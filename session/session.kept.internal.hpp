// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "session.kept.hpp"

namespace PIXELS::SESSION::KEPT {

constexpr STRING::Hot SEEN = "seen";

auto whose(const String &key) -> String;

struct Book {
  STRING::Hot file = "";
  Map<String, String> known, changed;
  Flag asking = false;
  Float after = 0.0f;
};

auto user() -> Book &;

auto pictures() -> Book &;

void note(Book &book, const String &key, const String &value);

void note(Whole document);

void write(Book &book, Flag last);

auto value(const Book &book, const String &key) -> const String *;

auto place(const Book &book) -> String;

auto lines(const Book &book) -> Lines;

auto known(Whole document) -> Flag;

}  // namespace PIXELS::SESSION::KEPT
