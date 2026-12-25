// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <format>
#include <iterator>
#include <optional>
#include <string_view>
#include <utility>

#include "session.guard.internal.hpp"
#include "session.places.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::GUARD;

constexpr STRING::Hot FOLDER = "/journals", ENDING = ".journal";
constexpr std::string_view CAUSES[] = {"open", "saved", "closed", "discarded"};

template <typename Number>
auto counted(std::string_view &text, Number &number) -> Flag {
  const Char *end = text.data() + text.size();
  const auto [at, refusal] = std::from_chars(text.data(), end, number);
  if (refusal != std::errc{} || at == end || *at != '.') return false;
  text.remove_prefix(Whole(at - text.data()) + 1);
  return true;
}

auto parsed(const String &file) -> std::optional<Found> {
  Found found{.file = file};
  std::string_view text = file;
  text.remove_suffix(std::string_view(::ENDING).size());
  if (!::counted(text, found.number) || !::counted(text, found.began))
    return {};
  const auto cause = std::ranges::find(::CAUSES, text);
  if (cause == std::end(::CAUSES)) return {};
  found.cause = JOURNAL::Cause(cause - std::begin(::CAUSES));
  return found;
}

}  // namespace

auto PIXELS::SESSION::GUARD::GET::folder() -> String {
  const String state = PLACES::GET::state();
  return state.empty() ? state : state + ::FOLDER;
}

auto PIXELS::SESSION::GUARD::named(
  Whole number, Integer began, JOURNAL::Cause cause) -> String {
  return std::format("{}.{}.{}{}", number, began, ::CAUSES[cause], ::ENDING);
}

auto PIXELS::SESSION::GUARD::list() -> Vector<Found> {
  Vector<Found> all;
  for (const String &file : DISK::list(GET::folder(), ::ENDING))
    if (auto found = ::parsed(file)) all.push_back(std::move(*found));
  return all;
}

auto PIXELS::SESSION::GUARD::answer(const String &file, JOURNAL::Cause cause)
  -> DISK::Answer {
  const String folder = GET::folder() + "/";
  const auto found = ::parsed(file);
  DISK::Stand stand;
  DISK::File disk;
  if (!found) return DISK::ABSENT;
  if (const auto refused = DISK::stand(folder + file, stand)) return refused;
  DISK::Answer answer = DISK::open(folder + file, disk);
  if (answer == DISK::DONE)
    answer = DISK::rename(
      folder + file, folder + named(found->number, found->began, cause));
  DISK::close(disk);
  return answer;
}
