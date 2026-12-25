// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <set>

#include "../cartridge.hpp"
#include "session.kept.internal.hpp"
#include "session.values.held.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;

auto ages(const Lines &lines) -> Vector<std::pair<Whole, String>> {
  Vector<std::pair<Whole, String>> all;
  std::set<String> met;
  for (const auto &[key, text] : lines.rows)
    if (const String one = KEPT::whose(key);
        !one.empty() && met.insert(one).second) {
      const String *seen = value(lines, one + KEPT::SEEN);
      const auto time =
        seen == nullptr ? std::nullopt : VALUES::held(*seen, Whole{0}, NONE);
      all.emplace_back(time.value_or(0), one);
    }
  return all;
}

}  // namespace

auto PIXELS::SESSION::KEPT::pruned(const Lines &lines, Whole most) -> Lines {
  auto all = ::ages(lines);
  if (all.size() <= most) return lines;
  std::ranges::stable_sort(all, {}, [](const auto &one) { return one.first; });
  std::set<String> gone;
  for (Whole at = 0; at < all.size() - most; ++at) gone.insert(all[at].second);
  Lines left = lines;
  std::erase_if(left.rows, [&](const auto &row) {
    return gone.contains(whose(row.first));
  });
  return left;
}
