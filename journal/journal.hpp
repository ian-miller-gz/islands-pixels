// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::JOURNAL {

using Bytes = Vector<Byte>;

constexpr Whole VERSION = 1;
constexpr Whole LARGEST = Whole{1} << 34;
constexpr Whole FRONT = Whole{1} << 16;

enum Health { WHOLE, TORN, DAMAGED, NEWER };

enum Cause { OPEN, SAVED, CLOSED, DISCARDED };

struct Head {
  Whole number = 0;
  String name, path;
  PICTURE::Size size;
  Whole bytes = 0;
  Integer time = 0;
  Integer began = 0;
  Whole standing = 0;
  Flag worked = false;
};

auto kept(const Bytes &bytes) -> Flag;

auto head(const Bytes &bytes, Head &head) -> Health;

struct Last {
  Whole edits = 0;
  Whole standing = 0;
  Integer time = 0;
  Health health = WHOLE;
};

auto last(const Bytes &bytes) -> Last;

}  // namespace PIXELS::JOURNAL
