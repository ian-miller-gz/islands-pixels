// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.hpp"

namespace PIXELS::JOURNAL::BYTES {

struct Body {
  const Byte *at = nullptr, *end = nullptr;
  Flag good = true;
};

void refuse(Body &body);

auto spent(const Body &body) -> Flag;

void whole(Bytes &out, Whole value);

auto whole(Body &body, Whole least, Whole most) -> Whole;

void integer(Bytes &out, Integer value);

auto integer(Body &body, Integer most) -> Integer;

void text(Bytes &out, const String &text);

auto text(Body &body, Whole most) -> String;

auto lead(Byte byte) -> Flag;

void fixed(Bytes &out, Whole value, Whole count);

auto fixed(const Byte *at, Whole count) -> Whole;

void raw(Bytes &out, const void *bytes, Whole count);

auto raw(Body &body, Whole count) -> const Byte *;

}  // namespace PIXELS::JOURNAL::BYTES
