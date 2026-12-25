// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.bytes.hpp"

namespace {
using namespace PIXELS;

constexpr Whole BITS = 7, MORE = Whole{1} << BITS, LOW = MORE - 1;
constexpr Whole EIGHT = 8, ALL = sizeof(Whole) * EIGHT;
constexpr Whole MARK = 0xc0, FOLLOWS = 0x80;

}  // namespace

void PIXELS::JOURNAL::BYTES::refuse(Body &body) {
  body.good = false;
  body.at = body.end;
}

auto PIXELS::JOURNAL::BYTES::spent(const Body &body) -> Flag {
  return body.good && body.at == body.end;
}

void PIXELS::JOURNAL::BYTES::whole(Bytes &out, Whole value) {
  for (; value > ::LOW; value >>= ::BITS)
    out.push_back(Byte((value & ::LOW) | ::MORE));
  out.push_back(Byte(value));
}

auto PIXELS::JOURNAL::BYTES::whole(Body &body, Whole least, Whole most)
  -> Whole {
  Whole value = 0, byte = ::MORE;
  for (Whole shift = 0; (byte & ::MORE) != 0; shift += ::BITS) {
    const Byte *at = raw(body, 1);
    if (at == nullptr) return 0;
    byte = fixed(at, 1);
    const Whole part = (byte & ::LOW) << shift;
    if (shift >= ::ALL || part >> shift != (byte & ::LOW)) {
      refuse(body);
      return 0;
    }
    value |= part;
  }
  if (value >= least && value <= most) return value;
  refuse(body);
  return 0;
}

void PIXELS::JOURNAL::BYTES::integer(Bytes &out, Integer value) {
  const Whole size = value < 0 ? ~Whole(value) : Whole(value);
  whole(out, size << 1 | Whole(value < 0));
}

auto PIXELS::JOURNAL::BYTES::integer(Body &body, Integer most) -> Integer {
  const Whole folded = whole(body, 0, Whole(most) << 1 | 1);
  const Integer size = Integer(folded >> 1);
  return (folded & 1) != 0 ? -size - 1 : size;
}

void PIXELS::JOURNAL::BYTES::text(Bytes &out, const String &text) {
  whole(out, text.size());
  raw(out, text.data(), text.size());
}

auto PIXELS::JOURNAL::BYTES::text(Body &body, Whole most) -> String {
  const Whole count = whole(body, 0, most);
  const Byte *at = raw(body, count);
  return at == nullptr ? String() : String(at, count);
}

auto PIXELS::JOURNAL::BYTES::lead(Byte byte) -> Flag {
  return (Whole(byte) & ::MARK) != ::FOLLOWS;
}

void PIXELS::JOURNAL::BYTES::fixed(Bytes &out, Whole value, Whole count) {
  for (; count > 0; --count, value >>= ::EIGHT) out.push_back(Byte(value));
}

auto PIXELS::JOURNAL::BYTES::fixed(const Byte *at, Whole count) -> Whole {
  Whole value = 0;
  while (count > 0) value = value << ::EIGHT | std::uint8_t(at[--count]);
  return value;
}

void PIXELS::JOURNAL::BYTES::raw(Bytes &out, const void *bytes, Whole count) {
  const Whole from = out.size();
  out.resize(from + count);
  std::copy_n(static_cast<const Byte *>(bytes), count, out.data() + from);
}

auto PIXELS::JOURNAL::BYTES::raw(Body &body, Whole count) -> const Byte * {
  if (!body.good || count > Whole(body.end - body.at)) {
    refuse(body);
    return nullptr;
  }
  const Byte *at = body.at;
  body.at += count;
  return at;
}
