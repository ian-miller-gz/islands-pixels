// SPDX-License-Identifier: AGPL-3.0-or-later
#include "gradient.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr KEYS::Row KEY = {
  .area = "Draw",
  .act = "Gradient",
  .chord = {.code = Whole('G')},
  .shared = true};

auto tip() -> ROSTER::Tip {
  if (GRADIENT::act().document != 0) return {};
  return {.size = 1, .inked = true};
}

const Flag filed = ROSTER::offer(
  ROSTER::Tool{
    .name = GRADIENT::NAME,
    .button = "tool.gradient",
    .page = "gradient.options",
    .key = ::KEY,
    .tip = ::tip,
    .picks = true});

}  // namespace
