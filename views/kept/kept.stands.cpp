// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::VALUES::Row;
using VIEWPORT::Stand;

constexpr STRING::Hot FITTED[] = {"canvas.upper.fitted", "canvas.lower.fitted"};
constexpr STRING::Hot MIDDLE[] = {"canvas.upper.middle", "canvas.lower.middle"};
constexpr STRING::Hot STEP[] = {"canvas.upper.step", "canvas.lower.step"};
constexpr Whole LAST = std::size(VIEWPORT::STEPS) - 1;

void taken(Flag &fitted, const String &text, Flag &done) {
  const auto number = SESSION::VALUES::held(text, Whole{0}, Whole{1});
  done = number.has_value();
  fitted = number.value_or(1) != 0;
}

void taken(VIEWPORT::Point &middle, const String &text, Flag &done) {
  const auto place = VIEWPORT::read(text);
  done = place.has_value();
  middle = place.value_or(VIEWPORT::Point{});
}

void taken(Whole &step, const String &text, Flag &done) {
  const auto number = SESSION::VALUES::held(text, Whole{0}, ::LAST);
  done = number.has_value();
  step = number.value_or(0);
}

auto written(Whole number) -> String { return std::to_string(number); }

auto written(Flag flag) -> String { return flag ? "1" : "0"; }

auto written(VIEWPORT::Point middle) -> String {
  return VIEWPORT::written(middle);
}

template <Whole REGION, auto Stand::*PART>
auto got(Whole document) -> String {
  return ::written(VIEWPORTS::GET::told(REGION, document).*PART);
}

template <Whole REGION, auto Stand::*PART>
auto set(Whole document, const String &text) -> Flag {
  Stand stand = VIEWPORTS::GET::told(REGION, document);
  Flag done = false;
  ::taken(stand.*PART, text, done);
  stand.middle = VIEWPORT::walled(
    stand.middle, SESSION::DOCUMENTS::GET::picture(document).size);
  VIEWPORTS::stand(REGION, document, stand);
  return done;
}

template <Whole REGION, auto Stand::*PART>
auto offered(const STRING::Hot (&keys)[SPLIT::REGIONS]) -> Flag {
  return SESSION::VALUES::offer(
    Row{
      .key = keys[REGION],
      .first = ::written(Stand{}.*PART),
      .whose = SESSION::VALUES::PICTURE,
      .get = ::got<REGION, PART>,
      .set = ::set<REGION, PART>});
}

template <Whole REGION>
auto offered() -> Flag {
  return ::offered<REGION, &Stand::fitted>(::FITTED) &&
         ::offered<REGION, &Stand::middle>(::MIDDLE) &&
         ::offered<REGION, &Stand::step>(::STEP);
}

const Flag filed = ::offered<SPLIT::UPPER>() && ::offered<SPLIT::LOWER>();

}  // namespace
