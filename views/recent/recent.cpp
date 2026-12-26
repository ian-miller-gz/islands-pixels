// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../text.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace KEPT = SESSION::RECENT;

constexpr STRING::Hot NAME = "recent", DOOR = "file";
constexpr STRING::Hot ROW = "file.recent", CLEAR = "file.clear";
constexpr RAISED::Control AT = {"pixels", "door.file"};
constexpr Whole AFTER = 30;
constexpr Float WIDEST = 360.0f, SIZE = 14.0f;

Vector<String> listed;

void raised() {
  ::listed = KEPT::GET::paths();
  Vector<MENU::Item> items;
  for (const String &one : KEPT::shown(::listed))
    items.push_back({.text = ROOM::cut(one, ::SIZE, ::WIDEST)});
  items.push_back({.text = PIXELS::TEXT::get(::CLEAR), .begins = true});
  MENU::raise(::NAME, items, ::AT);
}

void turned() {
  const Whole taken = MENU::taken(::NAME);
  if (taken < ::listed.size()) return SESSION::FILING::open(::listed[taken]);
  if (taken == ::listed.size()) KEPT::clear();
}

const Flag filed =
  MENU::offer(
    {.menu = ::DOOR,
     .id = ::ROW,
     .rank = ::AFTER,
     .act = ::raised,
     .able = [] { return !KEPT::GET::paths().empty(); }}) &&
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::turned});

}  // namespace
