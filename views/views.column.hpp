// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "views.room.hpp"

namespace PIXELS::VIEWS::COLUMN {

constexpr STRING::Hot BAR = "column.bar";

auto pulled(GUI::Handle page) -> Flag;

namespace GET {

auto depth() -> Float;

auto layers() -> ROOM::Box;

auto palette() -> ROOM::Box;

}  // namespace GET

}  // namespace PIXELS::VIEWS::COLUMN
