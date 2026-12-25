// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../composite.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace GET = VIEWS::SURFACE::GET;

constexpr STRING::Hot NONE = "none";

void stated(SHELL::Session &session) {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const STRING::Hot trial = GET::trial(front);
  session.print(
    std::format(
      "surface document {} lays {} uploads {} last {} waiting {} trial {} "
      "shown {:08x}",
      front, GET::lays(), GET::uploads(), GET::last(), GET::waiting(front),
      *trial == '\0' ? ::NONE : trial, COMPOSITE::digest(GET::shown(front))));
}

void owed(SHELL::Session &session) {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const Whole tiles = GET::waiting(front);
  const String told = tiles == 0 ? "settled" : std::format("owed {}", tiles);
  session.print(
    std::format("surface {} frame {}", told, VIEWS::TEXTURE::GET::frame()));
}

void faded(SHELL::Session &session) {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  session.print(
    std::format(
      "surface fade {} views {} late {}", GET::fades(front) ? "ready" : "none",
      GET::faded(), GET::behind()));
}

const Flag offered =
  COMMANDS::offer(
    {"surface", "", "Prints what is laid of the picture", ::stated}) &&
  COMMANDS::offer(
    {"surface", "owed", "Prints how many tiles are still owed", ::owed}) &&
  COMMANDS::offer(
    {"surface", "fade", "Prints how an opacity is followed", ::faded});

}  // namespace
