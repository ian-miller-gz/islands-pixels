// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::VALUES::Row;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "kept", RECENT = "recent", TOLD = "kept [<key>]";

auto affirmed(Flag on) -> STRING::Hot { return on ? "yes" : "no"; }

auto split() -> String {
  const auto arrangement = SPLIT::GET::arrangement();
  return arrangement.open ? std::format("open {:.2f}", arrangement.share)
                          : "shut";
}

void stated(SHELL::Session &session) {
  const auto &[document, origin, picture, history] =
    DOCUMENTS::GET::document(DOCUMENTS::GET::front());
  const auto [upper, lower] = SPLIT::GET::arrangement().views;
  const auto [w, h] = SESSION::BLANK::GET::size();
  session.print(
    std::format(
      "kept written {} pictures {} recent {} split {} views {} {} first {}x{} "
      "aimed {} edits {} unsaved {}",
      ::affirmed(SESSION::KEPT::GET::written()), SESSION::KEPT::GET::pictures(),
      SESSION::RECENT::GET::paths().size(), ::split(), upper, lower, w, h,
      document == 0 ? "none"
                    : PICTURE::layer(picture, picture.aimed).facts.name,
      history.count, ::affirmed(SESSION::FILING::GET::unsaved(document))));
}

void valued(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < 2) return ::stated(session);
  const Row *at = SESSION::VALUES::GET::row(said[1]);
  if (at == nullptr) return COMMANDS::refused(session, ::TOLD);
  const Whole front = DOCUMENTS::GET::front();
  const Flag pictured = at->whose == SESSION::VALUES::PICTURE;
  if (pictured && front == 0) return COMMANDS::refused(session, "no picture");
  session.print(said[1] + " " + at->get(pictured ? front : NONE));
}

void written(SHELL::Session &session) {
  session.print(String("written ") + ::affirmed(SESSION::KEPT::GET::written()));
}

void listed(SHELL::Session &session) {
  for (const String &path : SESSION::RECENT::GET::paths()) session.print(path);
  if (SESSION::RECENT::GET::paths().empty()) session.print("none");
}

const Flag offered =
  COMMANDS::offer({::NAME, "", "Prints what is kept", ::valued}) &&
  COMMANDS::offer(
    {::NAME, "written", "Prints whether the disk has it", ::written}) &&
  COMMANDS::offer({::RECENT, "", "Prints the last files", ::listed});

}  // namespace
