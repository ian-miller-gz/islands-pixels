// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../composite.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SWITCH[] = {"off", "on"}, ANSWER[] = {"no", "yes"};

auto ticked(const RECOLOUR::Told &told) -> String {
  if (!told.stands) return "none";
  if (!told.counted) return std::format("{} uncounted", ::SWITCH[told.on]);
  return std::format(
    "{} open {} kept {}", ::SWITCH[told.on], told.count.open, told.count.kept);
}

auto tried(const RECOLOUR::Told &told) -> String {
  const PIXELS::PALETTE::Colour now = COLOUR::GET::trial();
  if (!told.stands || now == COLOUR::GET::first().colour) return "none";
  return "#" + PIXELS::PALETTE::HEX::written(now, false);
}

void stated(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const RECOLOUR::Told &told = RECOLOUR::GET::told();
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "recolour {} trial {} working {} edits {} digest {:08x} shown {:08x}",
      ::ticked(told), ::tried(told), ::ANSWER[told.working],
      document.history.count, PICTURE::digest(document.picture),
      COMPOSITE::digest(SURFACE::GET::shown(front))));
}

void worked(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[stands, on, counted, working, count, found, landed] =
    RECOLOUR::GET::told();
  session.print(
    std::format(
      "recolour work {} edits {} found frames {} seconds {:.4f} landed "
      "frames {} seconds {:.4f}",
      working ? "stands" : "rests",
      DOCUMENTS::GET::document(front).history.count, found.frames,
      found.seconds, landed.frames, landed.seconds));
}

const Flag offered =
  COMMANDS::offer(
    {RECOLOUR::NAME, "", "Prints how the pixels go with a swatch", ::stated}) &&
  COMMANDS::offer(
    {RECOLOUR::NAME, "work", "Prints how long that took", ::worked});

}  // namespace
