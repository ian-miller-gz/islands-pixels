// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "views.face.hpp"
#include "views.frame.hpp"
#include "views.selection.hpp"
#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SELECT = TOOLS::SELECT;

constexpr STRING::Hot PAGE = "tools", ROWS = "select.rows";
constexpr STRING::Hot CHOSEN = "selected", REST = "place", IDLE = "idle";
constexpr Float DEEP = 56.0f;
constexpr Float LINE = 28.0f;
constexpr Whole ASKED = 9;

struct Joining {
  STRING::Hot button = "";
  SELECT::Join join = SELECT::NEW;
};
constexpr Joining JOINS[] = {
  {"select.new", SELECT::NEW},
  {"select.add", SELECT::ADD},
  {"select.subtract", SELECT::SUBTRACT},
  {"select.intersect", SELECT::INTERSECT}};

struct Act {
  STRING::Hot button = "";
  void (*act)(Whole document) = nullptr;
  auto (*able)(Whole document) -> Flag = nullptr;
};

auto standing(Whole document) -> Flag { return document != 0; }

auto selected(Whole document) -> Flag {
  return DOCUMENTS::GET::picture(document).selection != nullptr;
}

const Act ACTS[] = {
  {"select.all", SELECTION::all, ::standing},
  {"select.none", SELECTION::none, ::selected},
  {"select.invert", SELECTION::rest, ::standing},
  {"select.reselect", SELECTION::last,
   [](Whole document) { return SELECTION::GET::last(document) != nullptr; }}};

auto pressed(GUI::Handle page, STRING::Hot button) -> Flag {
  return FACE::GET::over() == page && GUI::GET::clicked(page, button);
}

void turned() {
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const Flag picks = SELECTION::GET::picks();
  GUI::set(page, ::ROWS, GUI::Visibility{picks});
  if (!picks) return;
  for (const auto &[button, join] : ::JOINS)
    if (::pressed(page, button)) SELECTION::choose(join);
  for (const auto &[button, join] : ::JOINS)
    GUI::set(
      page, button,
      GUI::Style{join == SELECTION::GET::join() ? ::CHOSEN : ::REST});
  const Whole front = DOCUMENTS::GET::front();
  for (const auto &[button, act, able] : ::ACTS) {
    if (::pressed(page, button) && !STEPS::GET::standing()) act(front);
    GUI::set(page, button, GUI::Style{able(front) ? ::REST : ::IDLE});
  }
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::ROWS, .stage = TURN, .rank = ::ASKED, .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::SELECTION::hang(GUI::Handle page, const Options &options) {
  const auto &[panel, deep] = options;
  const GUI::Position from = GUI::GET::position(page, panel);
  const Float turns = GET::picks() ? deep + ::DEEP : deep;
  GUI::Extent room = GUI::GET::extent(page, panel);
  room.h = turns + ::LINE;
  GUI::set(page, panel, room);
  GUI::set(page, ::ROWS, GUI::Position{from.x, from.y + deep});
  GUI::set(page, TURNS, GUI::Position{from.x, from.y + turns});
}
