// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <string_view>
#include <utility>

#include "text.internal.hpp"

namespace {
using namespace PIXELS;

constexpr Char GAP = ' ';
constexpr Char END = '\n';
constexpr Char RETURN = '\r';
constexpr STRING::Hot KINDS[] = {
  "name", "tooltip", "notice", "question", "row"};

auto kinded(const String &spelled) -> Flag {
  return std::ranges::any_of(
    ::KINDS, [&](std::string_view kind) { return kind == spelled; });
}

auto entered(TEXT::Catalogue &fresh, const String &line) -> Flag {
  const Whole first = line.find(::GAP);
  const Whole second = line.find(::GAP, first + 1);
  if (first == 0 || first == String::npos || second == String::npos)
    return false;
  const String id = line.substr(0, first), text = line.substr(second + 1);
  if (text.empty() || !::kinded(line.substr(first + 1, second - first - 1)))
    return false;
  if (!fresh.places.try_emplace(id, fresh.rows.size()).second) return false;
  fresh.rows.emplace_back(id, text);
  return true;
}

}  // namespace

auto PIXELS::TEXT::load(const Vector<Byte> &bytes) -> Status {
  Catalogue fresh;
  for (String line : STRING::split(String(bytes.begin(), bytes.end()), ::END)) {
    if (line.ends_with(::RETURN)) line.pop_back();
    if (!line.empty() && !::entered(fresh, line)) return 1;
  }
  fresh.generation = held().generation + 1;
  held() = std::move(fresh);
  return 0;
}

auto PIXELS::TEXT::open(STRING::Hot assets) -> Status {
  Vector<Byte> bytes;
  if (const Status refused = IO::read(String(assets) + CATALOGUE, bytes))
    return refused;
  return load(bytes);
}
