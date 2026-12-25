// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::SESSION::PLACES {

constexpr STRING::Hot NAME = "pixels";

namespace GET {

auto state() -> String;

auto data() -> String;

auto home() -> String;

}  // namespace GET

}  // namespace PIXELS::SESSION::PLACES
