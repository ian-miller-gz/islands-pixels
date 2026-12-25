// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "journal.record.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;

constexpr std::string_view JOURNALLED = "\x89PXJ\r\n\x1a\n";
constexpr std::string_view KEPT = "\x89PXS\r\n\x1a\n";
constexpr Whole STATED = 2, LENGTH = 4, KIND = 1, SUM = 4;
constexpr Whole FRAME = LENGTH + SUM;
static_assert(RECORD::FIRST == KEPT.size() + STATED);

auto begun(const Bytes &bytes, std::string_view signature) -> Flag {
  return bytes.size() >= RECORD::FIRST &&
         std::equal(signature.begin(), signature.end(), bytes.begin());
}

}  // namespace

auto PIXELS::JOURNAL::kept(const Bytes &bytes) -> Flag {
  return ::begun(bytes, ::KEPT);
}

void PIXELS::JOURNAL::RECORD::open(Bytes &out, Flag journal) {
  BYTES::raw(out, (journal ? ::JOURNALLED : ::KEPT).data(), ::KEPT.size());
  BYTES::fixed(out, VERSION, ::STATED);
}

auto PIXELS::JOURNAL::RECORD::opened(const Bytes &bytes, Flag &journal)
  -> Health {
  journal = ::begun(bytes, ::JOURNALLED);
  if (!journal && !::begun(bytes, ::KEPT)) return DAMAGED;
  const Whole version = BYTES::fixed(bytes.data() + ::KEPT.size(), ::STATED);
  if (version > VERSION) return NEWER;
  return version == VERSION ? WHOLE : DAMAGED;
}

void PIXELS::JOURNAL::RECORD::add(Bytes &out, Kind kind, const Bytes &body) {
  BYTES::fixed(out, ::KIND + body.size(), ::LENGTH);
  const Whole from = out.size();
  BYTES::fixed(out, kind, ::KIND);
  BYTES::raw(out, body.data(), body.size());
  BYTES::fixed(
    out, PIXELS::PICTURE::checksum(out.data() + from, out.size() - from),
    ::SUM);
}

auto PIXELS::JOURNAL::RECORD::next(const Bytes &bytes, Whole at, Record &record)
  -> Flag {
  const Whole left = bytes.size() - std::min(at, bytes.size());
  if (left < ::FRAME + ::KIND) return false;
  const Byte *from = bytes.data() + at;
  const Whole length = BYTES::fixed(from, ::LENGTH);
  if (length < ::KIND || length > left - ::FRAME) return false;
  from += ::LENGTH;
  if (
    PIXELS::PICTURE::checksum(from, length) !=
    BYTES::fixed(from + length, ::SUM))
    return false;
  record.kind = BYTES::fixed(from, ::KIND);
  record.body = {from + ::KIND, from + length};
  record.end = at + ::FRAME + length;
  return true;
}
