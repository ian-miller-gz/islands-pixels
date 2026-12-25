// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace COLOURS = SESSION::COLOURS::GET;
namespace SWATCHES = PIXELS::PALETTE;
namespace PANEL = VIEWS::PALETTE;

constexpr STRING::Hot NAME = "palette", LIST = "palette.rows";
constexpr STRING::Hot RANGE = "palette <from> <count>";
constexpr STRING::Hot PASTE = "palette paste <colours>";
constexpr Whole COUNT = 3, FROM = 1, MANY = 2;

auto spelled(Whole swatch) -> String {
  return swatch == NONE ? "none" : std::format("{}", swatch);
}

auto coloured(SWATCHES::Colour colour) -> String {
  return "#" + SWATCHES::HEX::written(colour, true);
}

void told(SHELL::Session &session, Whole front) {
  const auto &[id, origin, picture, history] = DOCUMENTS::GET::document(front);
  const String &note = VIEWS::FOOT::GET::note();
  session.print(
    std::format(
      "palette {} {} for {} framed {} first {} second {} scrolled {} edits {} "
      "note {}",
      picture.palette.name, picture.palette.swatches.size(),
      picture.palette.machine.empty() ? "none" : picture.palette.machine,
      ::spelled(PANEL::GET::aimed(front)), ::coloured(::COLOURS::first()),
      ::coloured(::COLOURS::second()),
      GUI::GET::first(PANEL::GET::page(), ::LIST), history.count,
      note.empty() ? "none" : note));
}

void listed(SHELL::Session &session, Whole front) {
  const Vector<String> &said = session.arguments;
  const auto &swatches = DOCUMENTS::GET::picture(front).palette.swatches;
  const Whole from = STRING::number<Whole>(said[::FROM], swatches.size());
  const Whole count = STRING::number<Whole>(said[::MANY], 0);
  if (from >= swatches.size() || count == 0)
    return COMMANDS::refused(session, ::RANGE);
  const Whole end = from + std::min(count, swatches.size() - from);
  for (Whole at = from; at < end; ++at)
    session.print(
      std::format(
        "swatch {} #{}", at,
        SWATCHES::HEX::written(SWATCHES::colour(swatches[at]), false)));
}

void pasted(SHELL::Session &session, Whole front) {
  String text;
  for (const String &one : session.arguments) text += one + " ";
  PANEL::paste(front, text);
}

void copied(SHELL::Session &session, Whole front) {
  session.print(SWATCHES::HEX::written(DOCUMENTS::GET::picture(front).palette));
}

template <void (*ACT)(SHELL::Session &, Whole)>
void acted(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  ACT(session, front);
}

void answered(SHELL::Session &session) {
  if (session.arguments.size() == ::COUNT) return ::acted<::listed>(session);
  ::acted<::told>(session);
}

const Flag offered =
  COMMANDS::offer(
    {::NAME, "", "Prints the palette or its swatches", ::answered}) &&
  COMMANDS::offer({::NAME, "paste", ::PASTE, ::acted<::pasted>}) &&
  COMMANDS::offer({::NAME, "copy", "palette copy", ::acted<::copied>});

}  // namespace
