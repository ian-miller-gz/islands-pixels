// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../cartridge.hpp"
#include "../../session.hpp"
#include "../../text.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::KEYS {

auto silenced() -> Flag;

void tick(GUI::Handle page);

void stand(GUI::Handle page);

void list(GUI::Handle page);

}  // namespace PIXELS::VIEWS::KEYS
