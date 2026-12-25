// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <string_view>
#include <utility>

#include "split.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SPLIT::View;

struct Kept {
  STRING::Hot name = "", before = "", stands = "";
};
std::array<Kept, SPLIT::REGIONS> kept;
Whole focused = SPLIT::UPPER;

void told(void (*View::*part)(Whole), STRING::Hot name, Whole region) {
  const View *view = SPLIT::view(name);
  if (view != nullptr && view->*part != nullptr) (view->*part)(region);
}

void changed(Whole region) {
  STRING::Hot &stands = ::kept[region].stands;
  const Flag loaded = SPLIT::GET::page(region) != GUI::NONE;
  const STRING::Hot now = loaded ? SPLIT::GET::view(region) : "";
  if (std::string_view(now) == stands) return;
  const STRING::Hot last = std::exchange(stands, now);
  ::told(&View::left, last, region);
  ::told(&View::stood, now, region);
}

void again() {
  for (Kept &one : ::kept) one.stands = "";
  SPLIT::settle();
}

const Flag stays =
  FACE::offer(FACE::Stay{.name = SPLIT::NAME, .stood = ::again});

}  // namespace

auto PIXELS::VIEWS::SPLIT::named(Whole region) -> STRING::Hot {
  const STRING::Hot name = ::kept[region].name;
  if (*name != '\0' || views().empty()) return name;
  return views().front().name;
}

void PIXELS::VIEWS::SPLIT::name(Whole region, STRING::Hot view) {
  ::kept[region].name = view;
}

void PIXELS::VIEWS::SPLIT::show(Whole region, STRING::Hot name, Flag focused) {
  const View *wanted = view(name);
  if (wanted == nullptr || region >= REGIONS) return;
  const std::string_view stood = GET::view(region);
  if (stood == wanted->name) return;
  Kept &now = ::kept[region];
  now.before = stood.empty() ? "" : named(region);
  now.name = wanted->name;
  if (!stood.empty()) return settle();
  if (!focused && roomy(whole()))
    return stand({.open = true, .share = GET::share(), .focus = GET::focus()});
  open(true);
  focus(region);
}

void PIXELS::VIEWS::SPLIT::settle() {
  if (const Whole now = GET::focus(); now != ::focused) {
    ::focused = now;
    if (taker().focused != nullptr) taker().focused(now);
  }
  for (Whole region = 0; region < REGIONS; ++region) ::changed(region);
}

auto PIXELS::VIEWS::SPLIT::GET::view(Whole region) -> STRING::Hot {
  return shown(region) ? named(region) : "";
}

auto PIXELS::VIEWS::SPLIT::GET::before(Whole region) -> STRING::Hot {
  return region < REGIONS ? ::kept[region].before : "";
}
