// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <set>

#include "session.documents.hpp"
#include "session.kept.internal.hpp"
#include "session.values.write.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;

constexpr STRING::Hot DIGITS = "0123456789abcdef";
constexpr Whole WIDE = 16;
constexpr Char END = '.';

auto prefix(Whole document) -> String {
  const Whole number = DOCUMENTS::GET::document(document).origin.number;
  return std::format("{:016x}{}", number, ::END);
}

}  // namespace

auto PIXELS::SESSION::KEPT::whose(const String &key) -> String {
  const Flag one = key.size() > ::WIDE && key[::WIDE] == ::END &&
                   key.find_first_not_of(::DIGITS) == ::WIDE;
  return one ? key.substr(0, ::WIDE + 1) : String();
}

auto PIXELS::SESSION::KEPT::known(Whole document) -> Flag {
  return value(pictures(), ::prefix(document) + KEPT::SEEN) != nullptr;
}

void PIXELS::SESSION::KEPT::note(Whole document) {
  Book &book = pictures();
  const String of = ::prefix(document);
  Flag other = false;
  for (const VALUES::Row &row : VALUES::GET::rows()) {
    if (row.whose != VALUES::PICTURE) continue;
    const String key = of + row.key, now = row.get(document);
    const String *last = value(book, key);
    if (last != nullptr && *last == now) continue;
    other = true;
    note(book, key, now);
  }
  if (other) note(book, of + KEPT::SEEN, std::to_string(DISK::GET::now()));
}

auto PIXELS::SESSION::KEPT::give(Whole document) -> Flag {
  Book &book = pictures();
  const String of = ::prefix(document);
  const Flag stood = known(document);
  note(book, of + KEPT::SEEN, std::to_string(DISK::GET::now()));
  if (!stood) return false;
  for (const VALUES::Row &row : VALUES::GET::rows()) {
    if (row.whose != VALUES::PICTURE) continue;
    const String *kept = value(book, of + row.key);
    if (kept == nullptr || !row.set(document, *kept))
      static_cast<void>(row.set(document, row.first));
  }
  return true;
}

auto PIXELS::SESSION::KEPT::GET::pictures() -> Whole {
  std::set<String> all;
  for (const auto *part : {&KEPT::pictures().known, &KEPT::pictures().changed})
    for (const auto &[key, text] : *part)
      if (const String one = whose(key); !one.empty()) all.insert(one);
  return all.size();
}
