// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>

#include "../cartridge.hpp"
#include "../work.hpp"
#include "session.kept.internal.hpp"
#include "session.places.hpp"
#include "session.recent.hpp"
#include "session.values.write.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using KEPT::Book;

constexpr Float AGAIN = 5.0f;

struct Page {
  VALUES::Change change;
  RECENT::Owed owed;
  Lines lines;
};

auto lists(const Book &book) -> Flag { return &book == &KEPT::user(); }

auto owes(const Book &book) -> Flag {
  const Flag list = ::lists(book) && RECENT::GET::owed() != RECENT::Owed{};
  return list || !book.changed.empty();
}

void landed(Book &book, const Page &page) {
  book.asking = false;
  if (page.change.answer != DISK::DONE)
    return void(book.after = DISK::GET::clock() + ::AGAIN);
  for (const auto &[key, value] : page.change.ours.rows) {
    book.known[key] = value;
    const auto at = book.changed.find(key);
    if (at != book.changed.end() && at->second == value) book.changed.erase(at);
  }
  if (::lists(book)) RECENT::settle(page.lines, page.owed);
}

auto turned(const Book &book) -> std::shared_ptr<Page> {
  const auto page = std::make_shared<Page>();
  page->change.path = KEPT::place(book);
  page->owed = RECENT::GET::owed();
  page->change.ours.rows = {book.changed.begin(), book.changed.end()};
  std::ranges::sort(page->change.ours.rows);
  for (const auto &[key, value] : page->change.ours.rows)
    page->change.keys.push_back(key);
  Page *own = page.get();
  page->change.amend = [own, list = ::lists(book)](Lines &lines) {
    if (list) RECENT::lay(lines, own->owed);
    if (!list) lines = KEPT::pruned(lines, KEPT::PICTURES);
    own->lines = lines;
  };
  return page;
}

}  // namespace

void PIXELS::SESSION::KEPT::note(
  Book &book, const String &key, const String &value) {
  const auto known = book.known.find(key);
  if (known != book.known.end() && known->second == value)
    book.changed.erase(key);
  else
    book.changed[key] = value;
}

void PIXELS::SESSION::KEPT::write(Book &book, Flag last) {
  const Float now = DISK::GET::clock();
  if (!::owes(book) || (!last && (book.asking || now < book.after))) return;
  const auto page = ::turned(book);
  if (page->change.path.empty()) return;
  book.asking = true;
  book.after = now + PERIOD / 2;
  WORK::SAVES::ask(
    {[page] { return VALUES::lay(page->change); },
     [&book, page] { ::landed(book, *page); },
     {}});
}

auto PIXELS::SESSION::KEPT::GET::written() -> Flag {
  return !::owes(user()) && !::owes(KEPT::pictures());
}
