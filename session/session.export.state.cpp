// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "session.export.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::EXPORT;

void opened(Whole document) { standing().sent.push_back({document, {}, {}}); }

void closed(Whole document) {
  std::erase_if(standing().sent, [document](const Sent &one) {
    return one.document == document;
  });
}

const Flag filed =
  DOCUMENTS::offer({.name = "export", .opened = ::opened, .closed = ::closed});

}  // namespace

auto PIXELS::SESSION::EXPORT::standing() -> Standing & {
  static Standing standing;
  return standing;
}

auto PIXELS::SESSION::EXPORT::sent(Whole document) -> Sent * {
  Vector<Sent> &all = standing().sent;
  const auto found = std::ranges::find(all, document, &Sent::document);
  return found == all.end() ? nullptr : &*found;
}

auto PIXELS::SESSION::EXPORT::making(Whole document) -> Held {
  for (const Held &one : standing().making)
    if (one->document == document) return one;
  return nullptr;
}

void PIXELS::SESSION::EXPORT::last(Whole document, const Last &last) {
  if (Sent *one = sent(document)) one->last = last;
}

auto PIXELS::SESSION::EXPORT::GET::last(Whole document) -> Last {
  if (const Held one = making(document)) return one->last;
  const Sent *one = sent(document);
  return one == nullptr ? Last{} : one->last;
}

auto PIXELS::SESSION::EXPORT::GET::working(Whole document) -> Flag {
  return making(document) != nullptr;
}

auto PIXELS::SESSION::EXPORT::GET::done(Whole document) -> Float {
  const Held one = making(document);
  return one ? Float(one->done) : 0.0f;
}
