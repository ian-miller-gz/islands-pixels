// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.regions.hpp"

#include <algorithm>
#include <array>
#include <iterator>

#include "../session.hpp"
#include "split/split.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SPLIT::LOWER;
using SPLIT::REGIONS;
using SPLIT::UPPER;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "regions";

void (*cross)(Whole document) = DOCUMENTS::close;

std::array<Whole, REGIONS> shown = {};
std::array<Flag, REGIONS> follows = {};
Flag parted = false;

void turned(Whole region, Whole document) {
  ::shown[region] = document;
  if (!::parted || ::follows[UPPER] || ::follows[LOWER]) ::shown.fill(document);
}

void fronted(Whole document) { ::turned(SPLIT::GET::focus(), document); }

void focused(Whole region) {
  ::parted = ::parted || region == LOWER;
  DOCUMENTS::front(::shown[region]);
}

void opened(Whole document) { std::ranges::replace(::shown, 0, document); }

void closed(Whole document) {
  const Vector<Whole> all = DOCUMENTS::GET::all();
  const auto at = std::ranges::find(all, document);
  if (at == all.end()) return;
  const Whole before = at == all.begin() ? 0 : *std::prev(at);
  const Whole next = std::next(at) == all.end() ? before : *std::next(at);
  std::ranges::replace(::shown, document, next);
  DOCUMENTS::front(::shown[SPLIT::GET::focus()]);
}

const Flag filed = [] {
  SPLIT::hold(
    {.front = VIEWS::REGIONS::set,
     .crossed = [](Whole, Whole document) { ::cross(document); },
     .focused = ::focused});
  return DOCUMENTS::offer(
    {.name = ::NAME,
     .opened = ::opened,
     .fronted = ::fronted,
     .closed = ::closed});
}();

}  // namespace

void PIXELS::VIEWS::REGIONS::set(Whole region, Whole document) {
  if (region >= SPLIT::REGIONS || !DOCUMENTS::GET::stands(document)) return;
  ::turned(region, document);
  DOCUMENTS::front(::shown[SPLIT::GET::focus()]);
}

void PIXELS::VIEWS::REGIONS::follow(Whole region, Flag on) {
  if (region >= SPLIT::REGIONS) return;
  ::follows[region] = on;
  if (on) set(region, ::shown[region == UPPER ? LOWER : UPPER]);
}

void PIXELS::VIEWS::REGIONS::crossed(void (*told)(Whole document)) {
  ::cross = told;
}

auto PIXELS::VIEWS::REGIONS::GET::document(Whole region) -> Whole {
  return region < SPLIT::REGIONS ? ::shown[region] : 0;
}
