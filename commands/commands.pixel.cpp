// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../composite.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot TOLD = "pixel <x> <y>";
constexpr Whole COUNT = 3, X = 1, Y = 2;

auto said(PICTURE::Colour colour) -> String {
  return std::format(
    "#{:02x}{:02x}{:02x}{:02x}", colour.red, colour.green, colour.blue,
    colour.alpha);
}

void told(SHELL::Session &session) {
  const Vector<String> &asked = session.arguments;
  if (asked.size() != ::COUNT) return COMMANDS::refused(session, ::TOLD);
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const PICTURE::Cell at{
    STRING::number<Integer>(asked[::X]), STRING::number<Integer>(asked[::Y])};
  const PICTURE::Picture &picture = VIEWS::SURFACE::GET::shown(front);
  session.print(
    std::format(
      "pixel {},{} shown {} layer {}", at.x, at.y,
      ::said(COMPOSITE::colour(picture, at)),
      ::said(COMPOSITE::aimed(picture, at))));
}

const Flag offered =
  COMMANDS::offer({"pixel", "", "Prints the colour of a pixel", ::told});

}  // namespace
