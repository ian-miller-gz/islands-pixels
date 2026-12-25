// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.bytes.hpp"

namespace PIXELS::JOURNAL::RECORD {

enum Kind { HEAD = 1, TILE, PICTURE, EDIT, WALK };

constexpr Whole KINDS = WALK + 1;
constexpr Whole FIRST = 10;

struct Record {
  Whole kind = 0;
  BYTES::Body body;
  Whole end = 0;
};

void open(Bytes &out, Flag journal);

auto opened(const Bytes &bytes, Flag &journal) -> Health;

void add(Bytes &out, Kind kind, const Bytes &body);

auto next(const Bytes &bytes, Whole at, Record &record) -> Flag;

void head(Bytes &out, const Head &head);
auto head(BYTES::Body &body) -> Head;

}  // namespace PIXELS::JOURNAL::RECORD
