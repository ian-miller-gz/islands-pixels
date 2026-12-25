// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Mask;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "selection";
constexpr STRING::Hot JOINS[] = {"new", "add", "subtract", "intersect"};
constexpr PICTURE::Row EVEN = 0x5555555555555555;

auto boxed(const Mask &mask) -> String {
  if (mask.tiles.empty()) return "none";
  const auto [from, to] = PICTURE::box(mask);
  return std::format(
    "{},{} {}x{}", from.x, from.y, to.x - from.x, to.y - from.y);
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  const PICTURE::Selection &standing = document.picture.selection;
  const Mask mask = standing ? *standing : Mask{document.picture.size, {}};
  session.print(
    std::format(
      "selection {} {} box {} pixels {} edits {} digest {:08x} working {}",
      SELECTION::GET::picks() ? ROSTER::GET::hand().name : "none",
      ::JOINS[SELECTION::GET::join()], ::boxed(mask), PICTURE::count(mask),
      document.history.count, PICTURE::digest(mask),
      SELECTION::GET::told().stands ? "yes" : "no"));
}

auto shown(ANTS::Slot slot) -> STRING::Hot {
  return ANTS::GET::shown(DOCUMENTS::GET::front(), slot) ? "shown" : "hidden";
}

void worked(SHELL::Session &session) {
  const auto &[stands, seconds] = SELECTION::GET::told();
  session.print(
    std::format(
      "selection work {} seconds {:.4f} standing {} hand {} uploads {}",
      stands ? "stands" : "rests", seconds, ::shown(ANTS::STANDING),
      ::shown(ANTS::HAND), ANTS::GET::uploads()));
}

void checkered(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  if (!SELECTION::vacant(front))
    return COMMANDS::refused(session, "the picture is not free");
  Mask mask{DOCUMENTS::GET::picture(front).size, {}};
  PICTURE::Rows rows{};
  for (Whole y = 0; y < PICTURE::SIDE; ++y) rows[y] = ::EVEN << y % 2;
  for (Whole tile = 0; tile < PICTURE::tiles(mask.size); ++tile)
    PICTURE::put(mask, tile, rows);
  SELECTION::take(front, mask, TOOLS::SELECT::NEW);
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints what is selected", ::told}) &&
  COMMANDS::offer(
    {::NAME, "work", "Prints how long the last selection took", ::worked}) &&
  COMMANDS::offer(
    {::NAME, "checker", "Selects every second pixel", ::checkered});

}  // namespace
