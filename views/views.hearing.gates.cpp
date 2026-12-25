// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "views.hearing.hpp"
#include "views.hearing.struck.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS::HEARING;

auto (*quiet)() -> Flag = nullptr;
auto (*watched)() -> STRING::Hot = nullptr;

auto filed() -> Vector<Gate> & {
  static Vector<Gate> rows;
  return rows;
}

}  // namespace

auto PIXELS::VIEWS::HEARING::offer(const Gate &gate) -> Flag {
  ::filed().push_back(gate);
  std::ranges::sort(::filed(), {}, [](const Gate &one) {
    return std::tuple(one.rank, std::string_view(one.name));
  });
  return true;
}

void PIXELS::VIEWS::HEARING::silence(auto (*asked)()->Flag) { ::quiet = asked; }

void PIXELS::VIEWS::HEARING::focused(auto (*asked)()->STRING::Hot) {
  ::watched = asked;
}

auto PIXELS::VIEWS::HEARING::gated(const Struck &struck) -> Flag {
  return std::ranges::any_of(::filed(), [&](const Gate &gate) {
    return gate.hear(struck.chord, struck.repeated) == TAKEN;
  });
}

auto PIXELS::VIEWS::HEARING::silenced(const KEYS::Chord &chord) -> Flag {
  return KEYS::plain(chord) && GET::silent();
}

auto PIXELS::VIEWS::HEARING::GET::silent() -> Flag {
  return ::quiet != nullptr && ::quiet();
}

auto PIXELS::VIEWS::HEARING::view() -> STRING::Hot {
  return ::watched == nullptr ? "" : ::watched();
}
