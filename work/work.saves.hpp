// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "work.hpp"

namespace PIXELS::WORK::SAVES {

void ask(Job job);

void turn();

void finish();

namespace GET {

auto waiting() -> Whole;

}  // namespace GET

}  // namespace PIXELS::WORK::SAVES
