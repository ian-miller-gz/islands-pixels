// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.panes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS::CONVERT;
namespace QUANTIZE = PURE::QUANTIZE;

struct Trying {
  VIEWS::CONVERT::Trial trial = VIEWS::CONVERT::WIDTH;
  Whole asks = 0;
  Flag asked = false;
  Vector<Float> seconds;
};
Trying trying;

constexpr Float FAR = 16.0f;
constexpr Integer NOTCHES = 4;

constexpr void (*CHANGES[])() = {
  [] { numbers().sides.w ^= 1; }, [] { numbers().count ^= 1; },
  [] { numbers().strengths[numbers().dither] ^= 1; }};

}  // namespace

void PIXELS::VIEWS::CONVERT::trial(Trial trial, Whole asks) {
  ::trying = {trial, asks, false, {}};
}

void PIXELS::VIEWS::CONVERT::tried() {
  auto &[trial, asks, asked, seconds] = ::trying;
  if (asks == 0 || trial == PULL || !MAKER::GET::fresh()) return;
  if (asked) seconds.push_back(MAKER::GET::seconds());
  asked = seconds.size() < asks;
  if (asked)
    ::CHANGES[trial]();
  else
    asks = 0;
}

auto PIXELS::VIEWS::CONVERT::strayed(
  const VIEWPORT::Stand &stand, Sides made, Whole side) -> VIEWPORT::Stand {
  auto &[trial, asks, asked, seconds] = ::trying;
  if (asks == 0 || trial != PULL) return stand;
  const Float by = --asks % 2 == 0 ? ::FAR : -::FAR;
  if (stand.fitted) return PURE::PANE::turned(stand, made, side, {}, ::NOTCHES);
  return PURE::PANE::pulled(stand, made, side, {by, by});
}

auto PIXELS::VIEWS::CONVERT::GET::trial() -> const Vector<Float> & {
  return ::trying.seconds;
}
