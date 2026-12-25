// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot REGIONS[] = {"upper", "lower"}, NOTHING = "none";

auto framed(const VIEWPORT::Window &window) -> String {
  const auto &[from, to] = window;
  if (to.x <= from.x && to.y <= from.y) return ::NOTHING;
  return std::format("{},{},{},{}", from.x, from.y, to.x, to.y);
}

auto line(Whole region) -> String {
  const VIEWPORT::Point middle = PREVIEW::GET::middle(region);
  return std::format(
    "preview {} document {} size {} best {} window {} middle {},{}",
    ::REGIONS[region], VIEWS::REGIONS::GET::document(region),
    PREVIEW::GET::scale(region),
    PREVIEW::GET::chosen(region) == VIEWPORT::PREVIEW::BEST ? "yes" : "no",
    ::framed(PREVIEW::GET::window(region)), middle.x, middle.y);
}

void told(SHELL::Session &session) {
  Flag any = false;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    if (!PREVIEW::GET::shown(region)) continue;
    session.print(::line(region));
    any = true;
  }
  if (!any) COMMANDS::refused(session, "no preview");
}

const Flag filed =
  COMMANDS::offer({"preview", "", "Prints what each preview shows", ::told});

}  // namespace
