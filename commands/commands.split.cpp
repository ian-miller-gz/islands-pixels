// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SPLIT::LOWER;
using SPLIT::UPPER;

constexpr STRING::Hot NAME = "split", NOTHING = "none";
constexpr STRING::Hot TOLD = "split [<share> | shut]";

auto named(std::string_view text) -> std::string_view {
  return text.empty() ? ::NOTHING : text;
}

auto given() -> Float {
  const Whole stands = SPLIT::GET::focus();
  const ROOM::Box body = ROOM::boxed(SPLIT::GET::body(stands));
  return ROOM::GET::window().w - ROOM::AIR - body.x - body.w;
}

void stated(SHELL::Session &session) {
  session.print(
    std::format(
      "split open {} share {:.2f} focus {} views {} {} documents {} {} tabs {} "
      "given {:.0f}",
      SPLIT::GET::opened() ? "yes" : "no", SPLIT::GET::share(),
      SPLIT::GET::focus() == UPPER ? "upper" : "lower",
      ::named(SPLIT::GET::view(UPPER)), ::named(SPLIT::GET::view(LOWER)),
      REGIONS::GET::document(UPPER), REGIONS::GET::document(LOWER),
      SESSION::DOCUMENTS::GET::all().size(), ::given()));
}

void taken(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < 2) return ::stated(session);
  const Float share = STRING::number<Float>(said[1], -1.0f);
  if (!(share >= 0.0f && share <= 1.0f))
    return COMMANDS::refused(session, ::TOLD);
  SPLIT::share(share);
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::TOLD, ::taken}) &&
  COMMANDS::offer(
    {::NAME, "shut", ::TOLD, [](SHELL::Session &) { SPLIT::open(false); }});

}  // namespace
