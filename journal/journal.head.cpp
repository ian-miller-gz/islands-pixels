// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.limits.hpp"
#include "journal.record.hpp"

namespace {
using namespace PIXELS;

auto cut(const String &name) -> String {
  return name.substr(0, JOURNAL::LIMIT::NAME);
}

auto kept(const String &path) -> String {
  return path.size() > JOURNAL::LIMIT::PATH ? String() : path;
}

}  // namespace

void PIXELS::JOURNAL::RECORD::head(Bytes &out, const Head &head) {
  BYTES::whole(out, head.number);
  BYTES::text(out, ::cut(head.name));
  BYTES::text(out, ::kept(head.path));
  BYTES::whole(out, head.size.w);
  BYTES::whole(out, head.size.h);
  BYTES::whole(out, head.bytes);
  BYTES::integer(out, head.time);
  BYTES::integer(out, head.began);
  BYTES::whole(out, head.standing);
  BYTES::whole(out, Whole(head.worked));
}

auto PIXELS::JOURNAL::RECORD::head(BYTES::Body &body) -> Head {
  Head head;
  head.number = BYTES::whole(body, 0, LIMIT::NUMBER);
  head.name = BYTES::text(body, LIMIT::NAME);
  head.path = BYTES::text(body, LIMIT::PATH);
  head.size.w = BYTES::whole(body, 1, PIXELS::PICTURE::MOST);
  head.size.h = BYTES::whole(body, 1, PIXELS::PICTURE::MOST);
  head.bytes = BYTES::whole(body, 0, LIMIT::NUMBER);
  head.time = BYTES::integer(body, LIMIT::TIME);
  head.began = BYTES::integer(body, LIMIT::TIME);
  head.standing = BYTES::whole(body, 0, LIMIT::NUMBER);
  head.worked = BYTES::whole(body, 0, 1) != 0;
  return head;
}

auto PIXELS::JOURNAL::head(const Bytes &bytes, Head &head) -> Health {
  Flag journal = false;
  if (const Health health = RECORD::opened(bytes, journal)) return health;
  RECORD::Record record;
  if (
    !RECORD::next(bytes, RECORD::FIRST, record) || record.kind != RECORD::HEAD)
    return DAMAGED;
  const Head read = RECORD::head(record.body);
  if (!BYTES::spent(record.body)) return DAMAGED;
  head = read;
  return WHOLE;
}
