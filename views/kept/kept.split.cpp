// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::VALUES::Row;
using SPLIT::Arrangement;

constexpr STRING::Hot OPEN = "1", SHUT = "0";

auto now() -> Arrangement { return SPLIT::GET::arrangement(); }

auto opened(Whole, const String &text) -> Flag {
  Arrangement wanted = ::now();
  wanted.open = text == ::OPEN;
  SPLIT::arrange(wanted);
  return wanted.open || text == ::SHUT;
}

auto shared(Whole, const String &text) -> Flag {
  const auto share = SESSION::VALUES::held(text, 0.0f, 1.0f);
  if (!share) return false;
  Arrangement wanted = ::now();
  wanted.share = *share;
  SPLIT::arrange(wanted);
  return true;
}

template <Whole REGION>
auto view(Whole, const String &text) -> Flag {
  if (!text.empty() && !SPLIT::filed(text)) return false;
  Arrangement wanted = ::now();
  wanted.views[REGION] = text.c_str();
  SPLIT::arrange(wanted);
  return true;
}

template <Whole REGION>
auto viewed(Whole) -> String {
  return ::now().views[REGION];
}

const Flag filed =
  SESSION::VALUES::offer(
    Row{
      .key = "split.open",
      .first = ::SHUT,
      .get = [](Whole) -> String { return ::now().open ? ::OPEN : ::SHUT; },
      .set = ::opened}) &&
  SESSION::VALUES::offer(
    Row{
      .key = "split.share",
      .first = std::format("{:.4f}", SPLIT::SHARE),
      .get = [](Whole) { return std::format("{:.4f}", ::now().share); },
      .set = ::shared}) &&
  SESSION::VALUES::offer(
    Row{
      .key = "split.upper",
      .get = ::viewed<SPLIT::UPPER>,
      .set = ::view<SPLIT::UPPER>}) &&
  SESSION::VALUES::offer(
    Row{
      .key = "split.lower",
      .get = ::viewed<SPLIT::LOWER>,
      .set = ::view<SPLIT::LOWER>});

}  // namespace
