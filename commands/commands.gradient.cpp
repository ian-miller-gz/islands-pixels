// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.colours.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "gradient", LINEAR = "linear", RADIAL = "radial";
constexpr STRING::Hot REGION = "region", LAYER = "layer";
constexpr STRING::Hot TOLD = "gradient [<x> <y> <x> <y>]";
constexpr STRING::Hot CHOSEN =
  "gradient linear | radial <pattern> <colours> [region]";
constexpr Whole PATTERN = 2, STEPS = 3, WHERE = 4, PULLED = 5;
constexpr Float MIDDLE = 0.5f;

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[form, pattern, steps, region] = GRADIENT::GET::choice();
  const auto &[from, to] = GRADIENT::GET::told().ends;
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "gradient {} {} steps {} {} from {},{} to {},{} colours {} laid {} "
      "edits {} digest {:08x} owed {}",
      form == TOOLS::GRADIENT::LINEAR ? ::LINEAR : ::RADIAL,
      PATTERNS::name(pattern), steps, region ? ::REGION : ::LAYER, from.x,
      from.y, to.x, to.y, COMMANDS::colours(document.picture),
      DRAFT::GET::told().laid, document.history.count,
      PICTURE::digest(document.picture), DRAFT::GET::owed()));
}

void pulled(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == 1) return ::told(session);
  if (said.size() != ::PULLED) return COMMANDS::refused(session, ::TOLD);
  const auto placed = [&](Whole at) {
    return VIEWPORT::Point{
      Float(STRING::number<Integer>(said[at])) + ::MIDDLE,
      Float(STRING::number<Integer>(said[at + 1])) + ::MIDDLE};
  };
  ROSTER::take(GRADIENT::NAME);
  if (!PRESS::feed({placed(1), placed(3)}, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

template <TOOLS::GRADIENT::Form FORM>
void chosen(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Flag region = said.size() == ::WHERE + 1 && said[::WHERE] == ::REGION;
  if (!region && said.size() != ::WHERE)
    return COMMANDS::refused(session, ::CHOSEN);
  const auto pattern = PATTERNS::named(said[::PATTERN]);
  if (!pattern) return COMMANDS::refused(session, ::CHOSEN);
  ROSTER::take(GRADIENT::NAME);
  GRADIENT::choose(
    {FORM, *pattern, STRING::number<Whole>(said[::STEPS]), region});
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::TOLD, ::pulled}) &&
  COMMANDS::offer(
    {::NAME, ::LINEAR, ::CHOSEN, ::chosen<TOOLS::GRADIENT::LINEAR>}) &&
  COMMANDS::offer(
    {::NAME, ::RADIAL, ::CHOSEN, ::chosen<TOOLS::GRADIENT::RADIAL>});

}  // namespace
