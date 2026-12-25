// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <optional>
#include <utility>

#include "../cartridge.hpp"
#include "../work.hpp"
#include "session.values.write.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;

constexpr Float PAUSE = 0.25f;

Flag asking = false;
std::optional<Float> last;

void landed(const VALUES::Change &change) {
  ::asking = false;
  VALUES::Known &known = VALUES::known();
  if (change.answer == DISK::DONE)
    for (const auto &[key, value] : change.seen.rows) known.values[key] = value;
  else
    known.reset.insert(
      known.reset.end(), change.reset.begin(), change.reset.end());
}

auto owed(const VALUES::Row &row) -> Flag {
  if (row.whose != VALUES::SETTING) return false;
  const Map<String, String> &values = VALUES::known().values;
  const auto found = values.find(row.key);
  return found == values.end() || found->second != row.get(NONE);
}

void gathered(VALUES::Change &change, const VALUES::Row &row) {
  const String key = row.key, value = row.get(NONE);
  if (!::owed(row) && !std::ranges::contains(change.reset, key)) return;
  change.keys.push_back(key);
  change.seen.rows.emplace_back(key, value);
  if (value != row.first) change.ours.rows.emplace_back(key, value);
}

void asked() {
  const auto change = std::make_shared<VALUES::Change>();
  change->path = VALUES::place();
  if (change->path.empty()) return;
  change->reset = std::exchange(VALUES::known().reset, {});
  for (const VALUES::Row &row : VALUES::GET::rows()) ::gathered(*change, row);
  if (change->keys.empty()) return;
  ::asking = true;
  ::last = DISK::GET::clock();
  WORK::SAVES::ask(
    {[change] { return VALUES::lay(*change); },
     [change] { ::landed(*change); },
     {}});
}

}  // namespace

auto PIXELS::SESSION::VALUES::known() -> Known & {
  static Known known;
  return known;
}

void PIXELS::SESSION::VALUES::turn() {
  if (::asking || (::last && DISK::GET::clock() - *::last < ::PAUSE)) return;
  ::asked();
}

void PIXELS::SESSION::VALUES::close() { ::asked(); }

auto PIXELS::SESSION::VALUES::GET::written() -> Flag {
  return !::asking && known().reset.empty() &&
         std::ranges::none_of(rows(), ::owed);
}
