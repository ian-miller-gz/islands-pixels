// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../views.hpp"
#include "sized.hpp"

namespace {

constexpr Whole SIDE = 3;
constexpr STRING::Hot CHOSEN = "selected", REST = "place";

}  // namespace

void PIXELS::VIEWS::SIZED::places(GUI::Handle page) {
  for (Whole number = 0; number < ::SIDE * ::SIDE; ++number) {
    const String id = std::format("sized.place.{}", number);
    const Place one{number % ::SIDE, number / ::SIDE};
    if (!GET::working() && GUI::GET::clicked(page, id.c_str())) place(one);
  }
  for (Whole number = 0; number < ::SIDE * ::SIDE; ++number) {
    const String id = std::format("sized.place.{}", number);
    const Flag chosen = GET::place() == Place{number % ::SIDE, number / ::SIDE};
    GUI::set(page, id.c_str(), GUI::Style{chosen ? ::CHOSEN : ::REST});
  }
}
