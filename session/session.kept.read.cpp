// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "session.kept.internal.hpp"
#include "session.places.hpp"
#include "session.recent.hpp"
#include "session.values.write.hpp"

auto PIXELS::SESSION::KEPT::user() -> Book & {
  static Book book{.file = "kept.yaml"};
  return book;
}

auto PIXELS::SESSION::KEPT::pictures() -> Book & {
  static Book book{.file = "pictures.yaml"};
  return book;
}

auto PIXELS::SESSION::KEPT::place(const Book &book) -> String {
  const String folder = PLACES::GET::state();
  return folder.empty() ? folder : folder + "/" + book.file;
}

auto PIXELS::SESSION::KEPT::lines(const Book &book) -> Lines {
  Vector<Byte> bytes;
  if (const String path = place(book); !path.empty())
    static_cast<void>(DISK::read(path, bytes, VALUES::MOST));
  return SESSION::read(bytes);
}

auto PIXELS::SESSION::KEPT::value(const Book &book, const String &key)
  -> const String * {
  for (const auto *part : {&book.changed, &book.known})
    if (const auto at = part->find(key); at != part->end()) return &at->second;
  return nullptr;
}

void PIXELS::SESSION::KEPT::read() {
  user() = {.file = user().file};
  pictures() = {.file = pictures().file};
  const Lines own = lines(user());
  for (const VALUES::Row &row : VALUES::GET::rows()) {
    if (row.whose != VALUES::USER) continue;
    const String *kept = SESSION::value(own, row.key);
    if (kept == nullptr || !row.set(NONE, *kept))
      static_cast<void>(row.set(NONE, row.first));
    user().known[row.key] = row.get(NONE);
  }
  RECENT::read(own);
  for (const auto &[key, text] : lines(pictures()).rows)
    if (!key.empty()) pictures().known[key] = text;
}
