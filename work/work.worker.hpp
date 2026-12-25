// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "work.hpp"

namespace PIXELS::WORK {

void hand(Desk &desk);

auto taken(Desk &desk) -> Flag;

void wait(Desk &desk);

void join(Desk &desk);
void rest(Desk &desk);

}  // namespace PIXELS::WORK
