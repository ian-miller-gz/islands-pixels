// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "../views.hearing.hpp"
#include "../views.text.hpp"
#include "split.internal.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot AREA = "Views", TOOLTIP = ".tooltip";

}  // namespace

auto PIXELS::VIEWS::SPLIT::told(const View &view) -> String {
  const String id = String(view.title) + ::TOOLTIP;
  if (!PIXELS::TEXT::stated(id)) return {};
  return VIEWS::TEXT::told(
    id, VIEWS::HEARING::spelled(::AREA, PIXELS::TEXT::get(view.title)));
}
