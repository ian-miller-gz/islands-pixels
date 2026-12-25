// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <string_view>

#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "split.internal.hpp"
#include "split.row.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot OPENER = "region.split", OUTLINE = "region.outline";
constexpr STRING::Hot OWN = ".head", CHOSEN = "selected", REST = "entry";
constexpr Whole BUTTONS = 4;
constexpr Float WIDE = 28.0f, PAD = 16.0f, SIZE = 14.0f;
constexpr Float WEST = 4.0f, ROW = 96.0f;

auto button(Whole at) -> String { return std::format("region.view.{}", at); }

auto style(Flag chosen) -> GUI::Style { return {chosen ? ::CHOSEN : ::REST}; }

auto topmost(Whole region) -> Flag {
  return region == SPLIT::UPPER || !SPLIT::shown(SPLIT::UPPER);
}

auto own(GUI::Handle page, std::string_view stands, Float east) -> Float {
  for (const SPLIT::View &view : SPLIT::views()) {
    const Flag chosen = stands == view.name;
    if (*view.body != '\0') GUI::set(page, view.body, GUI::Visibility{chosen});
    const String id = String(view.name) + ::OWN;
    const Float wide = GUI::GET::extent(page, id.c_str()).w;
    if (wide <= 0.0f) continue;
    if (chosen) east -= wide;
    SPLIT::put(page, id, east, chosen ? wide : 0.0f);
  }
  return east;
}

auto chosen(GUI::Handle page, std::string_view stands, Float east) -> Float {
  const Vector<SPLIT::View> &views = SPLIT::views();
  for (Whole at = ::BUTTONS; at-- > 0;) {
    const String id = ::button(at);
    const Flag filed = at < views.size();
    const String text = filed ? PIXELS::TEXT::get(views[at].title) : "";
    const Float wide = ROOM::wide(text, ::SIZE) + ::PAD;
    const Flag fits = filed && east - wide >= ::ROW;
    if (fits) east -= wide + SPLIT::APART;
    SPLIT::put(page, id, east, fits ? wide : 0.0f);
    if (!fits) continue;
    GUI::set(page, id.c_str(), GUI::Text{text});
    GUI::set(page, id.c_str(), ::style(stands == views[at].name));
    GUI::TIP::note(page, id.c_str(), SPLIT::told(views[at]));
  }
  return east;
}

}  // namespace

void PIXELS::VIEWS::SPLIT::put(
  GUI::Handle page, const String &id, Float x, Float w) {
  const STRING::Hot name = id.c_str();
  GUI::set(page, name, GUI::Visibility{w > 0.0f});
  if (w <= 0.0f) return;
  GUI::set(page, name, GUI::Position{x, GUI::GET::position(page, name).y});
  GUI::set(page, name, GUI::Extent{w, GUI::GET::extent(page, name).h});
}

void PIXELS::VIEWS::SPLIT::press(Whole region) {
  const GUI::Handle page = GET::page(region);
  if (GUI::GET::clicked(page, ::OPENER)) open(!GET::opened());
  for (Whole at = 0; at < std::min(::BUTTONS, views().size()); ++at)
    if (GUI::GET::clicked(page, ::button(at).c_str()))
      show(region, views()[at].name);
  turn(region);
}

void PIXELS::VIEWS::SPLIT::dress(Whole region) {
  const GUI::Handle page = GET::page(region);
  const Float opener = ::topmost(region) ? ::WIDE : 0.0f;
  const Flag focused = GET::opened() && GET::focus() == region;
  Float east = box(region).w - opener;
  put(page, ::OPENER, east, opener);
  GUI::set(page, ::OPENER, ::style(GET::opened()));
  GUI::set(page, ::OUTLINE, GUI::Visibility{focused});
  east = ::own(page, GET::view(region), east);
  east = ::chosen(page, GET::view(region), east);
  row(region, ::WEST, east);
}
