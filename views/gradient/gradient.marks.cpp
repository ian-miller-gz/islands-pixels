// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using VIEWS::MARKS::Mark;

constexpr Mark GRADIENT = {
  "gradient",
  "................"
  ".##############."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##99887654321#."
  ".##############."
  "................"};

const Flag filed = VIEWS::MARKS::offer(::GRADIENT);

}  // namespace
