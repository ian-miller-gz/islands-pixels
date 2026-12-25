// SPDX-License-Identifier: AGPL-3.0-or-later
#include "marquee.hpp"

#include <algorithm>
#include <string_view>
#include <utility>

#include "../../work.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using ROSTER::Tool;

constexpr PICTURE::Size RESTING{16, 16};

struct Kept {
  STRING::Hot tool = "";
  Flag boxed = true;
  TOOLS::SELECT::Rule rule = {.size = ::RESTING};
};
Kept kept[] = {{MARQUEE::BOX}, {MARQUEE::ELLIPSE}, {MARQUEE::LASSO, false}};

auto found(std::string_view tool) -> Kept * {
  Kept *at = std::ranges::find(
    ::kept, tool, [](const Kept &one) { return std::string_view(one.tool); });
  return at == std::end(::kept) ? nullptr : at;
}

auto tool(
  STRING::Hot name, STRING::Hot button, STRING::Hot page, const KEYS::Row &key,
  Whole rank = 0) -> Flag {
  return ROSTER::offer(
           Tool{
             .name = name,
             .button = button,
             .page = page,
             .key = key,
             .tip = [] { return ROSTER::Tip{.size = 1}; },
             .rank = rank}) &&
         SELECTION::offer({.tool = name, .still = MARQUEE::still});
}

auto letter(STRING::Hot act, Char sign, Flag shared) -> KEYS::Row {
  return {
    .area = "Select",
    .act = act,
    .chord = {.code = Whole(sign)},
    .shared = shared};
}

const Flag filed =
  ::tool(
    MARQUEE::BOX, "tool.marquee", "marquee.options",
    ::letter("Marquee", 'M', true)) &&
  ::tool(
    MARQUEE::ELLIPSE, "tool.ellipse.marquee", "marquee.options",
    ::letter("Elliptical marquee", 'M', true), 1) &&
  ::tool(
    MARQUEE::LASSO, "tool.lasso", "lasso.options",
    ::letter("Lasso", 'Q', false));

}  // namespace

auto PIXELS::VIEWS::MARQUEE::act() -> Act & {
  static Act one;
  return one;
}

auto PIXELS::VIEWS::MARQUEE::drop() -> Flag {
  const Act last = std::exchange(act(), {});
  if (last.document == 0) return false;
  ANTS::hide(last.document, ANTS::HAND);
  SELECTION::cover(0);
  if (last.work) static_cast<void>(WORK::ACTS::halt(last.document));
  return true;
}

auto PIXELS::VIEWS::MARQUEE::hand() -> STRING::Hot {
  const Kept *kept = ::found(ROSTER::GET::hand().name);
  return kept == nullptr ? "" : kept->tool;
}

auto PIXELS::VIEWS::MARQUEE::rule(STRING::Hot tool) -> SELECT::Rule & {
  Kept *kept = ::found(tool);
  return kept == nullptr ? ::kept->rule : kept->rule;
}

auto PIXELS::VIEWS::MARQUEE::boxed(STRING::Hot tool) -> Flag {
  const Kept *kept = ::found(tool);
  return kept != nullptr && kept->boxed;
}
