// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "work.hpp"

namespace PIXELS::WORK::ACTS {

struct Act {
  Whole document = 0;
  STRING::Hot note = "";
  Job job;
};

auto ask(Act act) -> Flag;

auto again(Act act) -> Flag;

auto halt(Whole document) -> Flag;

void turn();

void close();

namespace GET {

auto busy(Whole document) -> Flag;

auto busy() -> Flag;

auto note() -> STRING::Hot;

}  // namespace GET

}  // namespace PIXELS::WORK::ACTS
