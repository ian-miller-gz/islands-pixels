// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <ctime>
#include <iterator>

#include "../../text.hpp"
#include "recover.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::RECOVER::Entry;
namespace KEPT = SESSION::RECOVER;

constexpr STRING::Hot CELLS[] = {".name", ".facts", ".time", ".cause"};
constexpr STRING::Hot CAUSES[] = {
  "recover.unsaved", "recover.saved", "recover.closed", "recover.discarded"};
constexpr STRING::Hot DATED = "%Y-%m-%d %H:%M";
constexpr Float SIZE = 14.0f, WIDE = 156.0f;
constexpr Float TOP = 32.0f, UNDER = 42.0f;
constexpr Whole STAMP = 32;

auto timed(Integer seconds) -> String {
  const std::time_t time = std::time_t(seconds);
  const std::tm *local = std::localtime(&time);
  std::array<Char, ::STAMP> text{};
  if (local == nullptr) return {};
  return {text.data(), std::strftime(text.data(), text.size(), ::DATED, local)};
}

constexpr STRING::Hot FACTS[] = {
  "recover.size", "recover.fact", "recover.facts"};

auto facts(const Entry &one) -> String {
  const Whole most = std::size(::FACTS) - 1;
  return PIXELS::TEXT::fill(
    ::FACTS[std::min(one.edits, most)],
    {std::to_string(one.size.w), std::to_string(one.size.h),
     std::to_string(one.edits)});
}

auto called(const Entry &one) -> String {
  if (!one.name.empty()) return ROOM::cut(one.name, ::SIZE, ::WIDE);
  const Flag newer = one.health == JOURNAL::NEWER;
  return PIXELS::TEXT::get(newer ? "note.newer" : "picture.untitled");
}

void written(GUI::Handle page, Whole place, const Entry &one) {
  const Flag newer = one.health == JOURNAL::NEWER;
  const Flag told = RECOVER::GET::mode() == RECOVER::LIST;
  const String texts[] = {
    ::called(one), newer ? String() : ::facts(one), ::timed(one.time),
    told ? PIXELS::TEXT::get(::CAUSES[one.cause]) : String()};
  const String row = String(RECOVER::ROWS) + "." + std::to_string(place);
  for (Whole cell = 0; cell < std::size(::CELLS); ++cell)
    GUI::set(page, (row + ::CELLS[cell]).c_str(), GUI::Text{texts[cell]});
}

}  // namespace

void PIXELS::VIEWS::RECOVER::size(GUI::Handle page) {
  const Flag offered = standing().mode == OFFER;
  const Whole count = offered ? KEPT::GET::offered(standing().path).size()
                              : KEPT::GET::entries().size();
  const Float deep = PITCH * Float(std::clamp<Whole>(count, 1, MOST));
  const STRING::Hot panel = "recover.window";
  GUI::set(
    page, panel,
    GUI::Extent{GUI::GET::extent(page, panel).w, ::TOP + deep + ::UNDER});
  GUI::set(page, ROWS, GUI::Extent{GUI::GET::extent(page, ROWS).w, deep});
  GUI::set(page, TAKE, GUI::Visibility{offered});
  GUI::set(page, DROP, GUI::Visibility{offered});
  GUI::set(page, OPEN, GUI::Visibility{!offered});
  GUI::set(
    page, "recover.none",
    GUI::Visibility{!offered && count == 0 && KEPT::GET::ready()});
}

void PIXELS::VIEWS::RECOVER::rows(GUI::Handle page) {
  const Vector<Whole> rows = GET::rows();
  GUI::set(page, ROWS, GUI::Rows{rows.size()});
  if (standing().mode == OFFER)
    GUI::set(page, ROWS, GUI::Cursor{GUI::Cursor::NONE});
  const Whole first = GUI::GET::first(page, ROWS);
  for (Whole place = 0; place < MOST && first + place < rows.size(); ++place)
    ::written(page, place, KEPT::GET::entries()[rows[first + place]]);
}
