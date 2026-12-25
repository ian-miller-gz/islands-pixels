// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot AREA = "Draw";

template <Integer STEPS>
auto stepped() -> Flag {
  const auto step = ROSTER::GET::hand().step;
  if (step != nullptr) step(STEPS);
  return step != nullptr;
}

auto row(STRING::Hot act, Char sign) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(sign)},
    .repeats = true};
}

const Flag filed =
  HEARING::offer(HEARING::Act{::row("Larger", ']'), ::stepped<1>}) &&
  HEARING::offer(HEARING::Act{::row("Smaller", '['), ::stepped<-1>});

}  // namespace
