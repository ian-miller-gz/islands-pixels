// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.press.hpp"

#include <algorithm>
#include <string_view>
#include <tuple>
#include <utility>

#include "../cartridge.hpp"
#include "../session.hpp"
#include "views.press.internal.hpp"
#include "views.regions.hpp"
#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PRESS::Taker;

constexpr STRING::Hot NAME = "press";

auto filed() -> Vector<Taker> & {
  static Vector<Taker> rows;
  return rows;
}

void closed(Whole document) {
  if (PRESS::held().pull.document == document) static_cast<void>(PRESS::drop());
}

const Flag offered =
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::PULL,
      .escape = PRESS::drop,
      .stands = [] { return PRESS::held().stands; }}) &&
  SESSION::DOCUMENTS::offer({.name = ::NAME, .closed = ::closed});

}  // namespace

auto PIXELS::VIEWS::PRESS::held() -> Held & {
  static Held one;
  return one;
}

auto PIXELS::VIEWS::PRESS::takers() -> const Vector<Taker> & {
  return ::filed();
}

auto PIXELS::VIEWS::PRESS::offer(const Taker &taker) -> Flag {
  ::filed().push_back(taker);
  std::ranges::sort(::filed(), {}, [](const Taker &one) {
    return std::tuple(one.rank, std::string_view(one.name));
  });
  return true;
}

auto PIXELS::VIEWS::PRESS::drop() -> Flag {
  if (!held().stands) return false;
  const Taker taker = std::exchange(held(), {}).taker;
  if (taker.drop != nullptr) taker.drop();
  return true;
}

void PIXELS::VIEWS::PRESS::begin(const Pull &pull) {
  const auto at = std::ranges::find_if(::filed(), [&](const Taker &taker) {
    return taker.wants != nullptr && taker.wants(pull);
  });
  if (at != ::filed().end()) held() = {true, *at, pull};
}

void PIXELS::VIEWS::PRESS::turn(Pull pull) {
  const auto turn = held().taker.turn;
  if (turn != nullptr) turn(pull);
  if (pull.closed) held() = {};
}

auto PIXELS::VIEWS::PRESS::kept(const Pull &pull) -> Flag {
  return GET::shown(pull.region) &&
         REGIONS::GET::document(pull.region) == pull.document;
}

auto PIXELS::VIEWS::PRESS::GET::taker() -> STRING::Hot {
  return held().stands ? held().taker.name : "";
}

auto PIXELS::VIEWS::PRESS::GET::rank() -> Whole {
  return held().stands ? held().taker.rank : NONE;
}
