// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <string_view>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot REGIONS[] = {"upper", "lower"}, NOTHING = "none";

auto stepped(Whole step) -> String {
  const auto [up, down] = VIEWPORT::STEPS[step];
  return down > 1 ? std::format("1/{}", down) : std::to_string(up);
}

auto pointed(Whole region, Whole document) -> String {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  const PICTURE::Picture &picture = SURFACE::GET::shown(document);
  const VIEWPORT::Cell cell = VIEWPORT::cell(hover.at);
  const Flag over = hover.over && hover.region == region &&
                    VIEWPORT::inside(cell, picture.size);
  if (!over) return std::format("place {} colour {}", ::NOTHING, ::NOTHING);
  return std::format(
    "place {},{} colour {}", cell.x, cell.y,
    FOOT::written(COMPOSITE::colour(picture, cell)));
}

auto line(Whole region) -> String {
  const Whole document = VIEWS::REGIONS::GET::document(region);
  const VIEWPORT::Stand stand = VIEWPORTS::GET::standing(region);
  const VIEWPORT::Point middle = VIEWPORT::middle(
    VIEWPORTS::GET::window(region).from, VIEWPORTS::GET::screen(region),
    stand.step);
  const std::string_view taker = PRESS::GET::taker();
  return std::format(
    "canvas {} document {} step {} middle {},{} fitted {} {} taker {} edits "
    "{} lays {} uploads {}",
    ::REGIONS[region], document, ::stepped(stand.step), middle.x, middle.y,
    stand.fitted ? "yes" : "no", ::pointed(region, document),
    taker.empty() ? ::NOTHING : taker,
    SESSION::DOCUMENTS::GET::document(document).history.count,
    SURFACE::GET::lays(), SURFACE::GET::uploads());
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

const Flag filed =
  COMMANDS::offer({"canvas", "", "Prints what each canvas shows", ::told});

}  // namespace
