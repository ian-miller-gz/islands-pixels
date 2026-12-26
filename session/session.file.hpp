// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::SESSION::FILING {

constexpr STRING::Hot ENDING = ".pixels", PNG = ".png";

enum Kind { OPENED, SAVED, EXPORTED };

enum Answer {
  DONE,
  STANDS,
  CHANGED,
  ABSENT,
  UNREADABLE,
  UNWRITABLE,
  FULL,
  BROKEN,
  ALIEN,
  DAMAGED,
  NEWER,
  LARGE,
  HALTED
};

struct Landed {
  Kind kind = OPENED;
  Answer answer = DONE;
  Whole document = 0;
  String path;
  Whole scale = 1;
};

void turn();

void unnamed(const String &name);

void open(const String &path);

void save(Whole document, const String &path, Flag replace);

auto ended(const String &path, STRING::Hot ending) -> String;

namespace GET {

auto landed() -> const Vector<Landed> &;

auto working(Kind kind) -> Whole;

auto saving(Whole document) -> Flag;

auto unsaved(Whole document) -> Flag;

auto name(Whole document) -> String;

auto path(Whole document) -> String;

auto image(Whole document) -> String;

auto folder() -> String;

}  // namespace GET

}  // namespace PIXELS::SESSION::FILING
