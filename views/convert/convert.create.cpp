// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../../text.hpp"
#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;

constexpr STRING::Hot BEFORE = "convert.before.size";
constexpr STRING::Hot AFTER = "convert.after.size", NOTE = "convert.note";
constexpr STRING::Hot SIZED = "canvas.size", GIVEN = "swatches.given";
constexpr Float PATIENCE = 0.25f;

constexpr STRING::Hot NOTES[] = {
  "", "convert.reading", "", "convert.unreadable", "convert.large"};

Flag waits = false;

auto told(const PURE::STAGES::Result &result) -> String {
  const String w = std::to_string(result.made.full.w);
  const String h = std::to_string(result.made.full.h);
  if (result.worn == PURE::COLOURS::MANY)
    return PIXELS::TEXT::fill(::SIZED, {w, h});
  return PIXELS::TEXT::fill(
    result.worn == 1 ? "convert.plain" : "convert.made",
    {w, h, std::to_string(result.worn)});
}

void sized(GUI::Handle page) {
  const auto &source = MAKER::GET::image().source;
  const auto *result = MAKER::GET::result();
  GUI::set(
    page, ::BEFORE,
    GUI::Text{
      source
        ? PIXELS::TEXT::fill(
            ::SIZED, {std::to_string(source->w), std::to_string(source->h)})
        : String()});
  GUI::set(
    page, ::AFTER, GUI::Text{result == nullptr ? String() : ::told(*result)});
}

}  // namespace

auto PIXELS::VIEWS::CONVERT::GET::note() -> STRING::Hot {
  const Flag late = MAKER::GET::image().number != 0 && !MAKER::GET::fresh() &&
                    MAKER::GET::seconds() > ::PATIENCE;
  const STRING::Hot note = ::NOTES[MAKER::GET::reading()];
  return *note == '\0' && (late || ::waits) ? "convert.converting" : note;
}

void PIXELS::VIEWS::CONVERT::create(GUI::Handle page) {
  const Flag able = MAKER::GET::image().number != 0;
  if (able && GUI::GET::clicked(page, CREATE)) ::waits = true;
  ::sized(page);
  const STRING::Hot note = GET::note();
  GUI::set(
    page, ::NOTE,
    GUI::Text{*note == '\0' ? String() : PIXELS::TEXT::get(note)});
  GUI::set(page, CREATE, GUI::Style{able ? "call" : IDLE});
  if (::waits && MAKER::create(PIXELS::TEXT::get(::GIVEN))) RAISED::lower();
}

void PIXELS::VIEWS::CONVERT::forget() { ::waits = false; }
