// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

namespace PIXELS::VIEWS::TEXT {

void lay(GUI::Handle page);

auto told(const String &id, const String &key) -> String;

}  // namespace PIXELS::VIEWS::TEXT
