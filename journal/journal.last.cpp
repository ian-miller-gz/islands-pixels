// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.limits.hpp"
#include "journal.record.hpp"
#include "journal.track.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;

struct Tail {
  Head head;
  Track track;
  Integer time = 0;
};
using Teller = Flag (*)(Tail &, BYTES::Body &);

auto number(BYTES::Body &body) -> Whole {
  return BYTES::whole(body, 0, LIMIT::NUMBER);
}

auto headed(Tail &tail, BYTES::Body &body) -> Flag {
  tail.head = RECORD::head(body);
  return BYTES::spent(body);
}

auto passed(Tail &, BYTES::Body &) -> Flag { return true; }

auto pictured(Tail &tail, BYTES::Body &body) -> Flag {
  tail.time = BYTES::integer(body, LIMIT::TIME);
  JOURNAL::begin(tail.track, ::number(body));
  return body.good;
}

auto edited(Tail &tail, BYTES::Body &body) -> Flag {
  tail.time = BYTES::integer(body, LIMIT::TIME);
  const Whole number = ::number(body), base = ::number(body);
  if (body.good) JOURNAL::step(tail.track, number, base);
  return body.good && tail.track.begun;
}

auto walked(Tail &tail, BYTES::Body &body) -> Flag {
  tail.time = BYTES::integer(body, LIMIT::TIME);
  const Whole standing = ::number(body);
  return body.good && JOURNAL::walk(tail.track, standing);
}

constexpr Teller TELLERS[RECORD::KINDS] = {nullptr,    ::headed, ::passed,
                                           ::pictured, ::edited, ::walked};

auto ended(const Bytes &bytes, Tail &tail) -> Health {
  RECORD::Record record;
  for (Whole at = RECORD::FIRST; at < bytes.size(); at = record.end) {
    if (!RECORD::next(bytes, at, record)) return TORN;
    if (record.kind == 0 || record.kind >= RECORD::KINDS) return DAMAGED;
    if (!::TELLERS[record.kind](tail, record.body)) return DAMAGED;
  }
  return WHOLE;
}

}  // namespace

auto PIXELS::JOURNAL::last(const Bytes &bytes) -> Last {
  Flag journal = false;
  if (const Health health = RECORD::opened(bytes, journal))
    return {.health = health};
  ::Tail tail;
  const Health health = ::ended(bytes, tail);
  const Track &track = tail.track;
  if (!track.begun) return {.health = DAMAGED};
  const auto stood = track.numbers.begin() + Integer(track.done);
  const auto newer =
    std::upper_bound(track.numbers.begin(), stood, tail.head.standing);
  return {Whole(stood - newer), standing(track), tail.time, health};
}
