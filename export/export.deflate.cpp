// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "export.deflate.internal.hpp"

namespace {
using namespace PIXELS::EXPORT::DEFLATE;

constexpr Whole SIGN = 0x789C, SIGNED = 16;
constexpr Whole PATIENT = 32, MARKS = 32768;
constexpr Whole AHEAD = 1 + LONGEST + LEAST, KEPT = 4 * WINDOW;
constexpr Whole PRIME = 65521, SUMMED = 65536, SUM = 32, EIGHT = 8;

void topped(Work &work, Whole value, Whole count) {
  while (count > 0) {
    count -= ::EIGHT;
    lay(work, value >> count & 0xFF, ::EIGHT);
  }
}

void summed(Work &work, const Vector<Byte> &bytes) {
  for (Whole at = 0; at < bytes.size(); at += ::SUMMED) {
    const Whole end = std::min(at + ::SUMMED, bytes.size());
    for (Whole each = at; each < end; ++each) {
      work.low += static_cast<unsigned char>(bytes[each]);
      work.high += work.low;
    }
    work.low %= ::PRIME;
    work.high %= ::PRIME;
  }
}

void marked(Work &work, Word mark) {
  if (work.marks.size() == ::MARKS) block(work, false);
  work.marks.push_back(mark);
}

void plain(Work &work) {
  ::marked(work, static_cast<unsigned char>(work.held[work.at - work.start]));
  ++work.at;
}

auto awaited(Work &work, const Match &now) -> Flag {
  if (now.length >= ::PATIENT) return false;
  const Match next = match(work, work.at + 1);
  if (next.length <= now.length) return false;
  work.waiting = next;
  work.known = true;
  return true;
}

void stepped(Work &work) {
  const Match now =
    std::exchange(work.known, false) ? work.waiting : match(work, work.at);
  enter(work, work.at);
  if (now.length == 0 || ::awaited(work, now)) return ::plain(work);
  ::marked(work, Word(now.length << LENGTH | now.distance));
  for (Whole each = 1; each < now.length; ++each) enter(work, work.at + each);
  work.at += now.length;
}

void turned(Work &work) {
  const Whole end = work.start + work.held.size();
  while (work.ended ? work.at < end : work.at + ::AHEAD <= end) ::stepped(work);
  if (work.at < work.start + ::KEPT) return;
  const Whole gone = work.at - WINDOW - work.start;
  work.held.erase(work.held.begin(), work.held.begin() + std::ptrdiff_t(gone));
  work.start += gone;
}

}  // namespace

auto PIXELS::EXPORT::DEFLATE::begin() -> Work {
  Work work;
  work.newest.resize(WINDOW);
  work.earlier.resize(WINDOW);
  ::topped(work, ::SIGN, ::SIGNED);
  return work;
}

void PIXELS::EXPORT::DEFLATE::feed(Work &work, const Vector<Byte> &bytes) {
  ::summed(work, bytes);
  work.held.insert(work.held.end(), bytes.begin(), bytes.end());
  ::turned(work);
}

void PIXELS::EXPORT::DEFLATE::end(Work &work) {
  work.ended = true;
  ::turned(work);
  block(work, true);
  if (work.count > 0) lay(work, 0, ::EIGHT - work.count);
  ::topped(work, work.high << ::SIGNED | work.low, ::SUM);
}

auto PIXELS::EXPORT::DEFLATE::ready(Work &work) -> Vector<Byte> {
  return std::exchange(work.made, {});
}
