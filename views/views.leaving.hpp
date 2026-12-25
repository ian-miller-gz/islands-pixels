// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::LEAVING {

struct Work {
  STRING::Hot name = "";
  auto (*unsaved)() -> Flag = nullptr;
  void (*save)() = nullptr;
};

auto offer(const Work &work) -> Flag;

void hold(void (*save)(Whole document));

void stay();

void close(Whole document);

void quit();

}  // namespace PIXELS::VIEWS::LEAVING
