// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Lattice;
using VIEWPORT::GRID::Count;

constexpr STRING::Hot REGIONS[] = {"upper", "lower"};
constexpr STRING::Hot TOLD = "grid cell <width> <height> [<left> <top>]";
constexpr Whole WIDE = 2, HIGH = 3, LEFT = 4, TOP = 5;
constexpr Whole SIDED = 4, PLACED = 6;

auto stated(Flag shown, Flag drawn, const Count &lines) -> String {
  return std::format(
    "{} {} {}x{}", shown ? "on" : "off", drawn ? "drawn" : "hidden",
    lines.across, lines.down);
}

auto line(Whole region) -> String {
  const Whole document = VIEWS::REGIONS::GET::document(region);
  const PICTURE::Size size = SURFACE::GET::shown(document).size;
  const Lattice cell = VIEWS::GRID::GET::lattice(document);
  const auto shown = VIEWS::GRID::GET::shown(region);
  const auto drawn = VIEWS::GRID::GET::drawn(region);
  const auto lines = [size](const Lattice &one) {
    return VIEWPORT::GRID::lines(size, one);
  };
  return std::format(
    "grid {} pixels {} cells {} cell {}x{} at {},{}", ::REGIONS[region],
    ::stated(shown.pixels, drawn.pixels, lines({1, 1, 0, 0})),
    ::stated(shown.cells, drawn.cells, lines(cell)), cell.w, cell.h, cell.x,
    cell.y);
}

void told(SHELL::Session &session) {
  Flag any = false;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    if (!PRESS::GET::shown(region)) continue;
    session.print(::line(region));
    any = true;
  }
  if (!any) COMMANDS::refused(session, "no picture");
}

void set(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole document = SESSION::DOCUMENTS::GET::front();
  if (said.size() != ::SIDED && said.size() != ::PLACED)
    return COMMANDS::refused(session, ::TOLD);
  if (document == 0) return COMMANDS::refused(session, "no picture");
  const auto number = [&said](Whole place, Whole standing) {
    const Integer wanted = place < said.size()
                             ? STRING::number<Integer>(said[place])
                             : Integer(standing);
    return Whole(std::max(wanted, Integer{0}));
  };
  const Lattice cell = VIEWS::GRID::GET::lattice(document);
  VIEWS::GRID::pull(
    document, {number(::WIDE, cell.w), number(::HIGH, cell.h),
               number(::LEFT, cell.x), number(::TOP, cell.y)});
  VIEWS::GRID::land();
}

const Flag filed =
  COMMANDS::offer({"grid", "", "Prints the grids of each canvas", ::told}) &&
  COMMANDS::offer({"grid", "cell", ::TOLD, ::set});

}  // namespace
