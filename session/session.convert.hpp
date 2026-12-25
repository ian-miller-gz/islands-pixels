// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../convert.hpp"

namespace PIXELS::SESSION::CONVERT {

enum Answer { TAKEN, ABSENT, LARGER, BUSY };

auto reduce(
  Whole document, const PIXELS::CONVERT::REDUCE::Choice &choice,
  const String &unnamed) -> Answer;

struct Wanted {
  Whole count = 0;
  PALETTE::Palette palette;
  PIXELS::CONVERT::QUANTIZE::Choice choice;
};

auto quantize(Whole document, const Wanted &wanted, const String &unnamed)
  -> Answer;

auto halt() -> Flag;

enum Reading { NOTHING, READING, READY, UNREADABLE, LARGE };

struct Image {
  Whole number = 0;
  String name;
  std::shared_ptr<const PIXELS::CONVERT::Source> source;
  PALETTE::Palette palette;
  Flag read = false;
};

void open(const String &path);

void take(Whole document, const String &unnamed);

void let();

void ask(PIXELS::CONVERT::STAGES::Ask ask, Flag held);

void drop();

auto create(const String &given) -> Flag;

void turn();

void close();

namespace GET {

auto working() -> Flag;

auto image() -> const Image &;

auto reading() -> Reading;

auto result() -> const PIXELS::CONVERT::STAGES::Result *;

auto results() -> Whole;

auto fresh() -> Flag;

auto seconds() -> Float;

}  // namespace GET

}  // namespace PIXELS::SESSION::CONVERT
