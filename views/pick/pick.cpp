// SPDX-License-Identifier: AGPL-3.0-or-later
#include "pick.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr KEYS::Row KEY = {
  .area = "Palette", .act = "Pick", .chord = {.code = Whole('I')}};

const Flag filed = ROSTER::offer(
  ROSTER::Tool{
    .name = PICK::NAME,
    .button = "tool.pick",
    .page = "pick.options",
    .key = ::KEY,
    .tip = [] { return ROSTER::Tip{.size = 1}; }});

}  // namespace
