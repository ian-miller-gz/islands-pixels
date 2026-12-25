// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include <common.hpp>

namespace PIXELS::VIEWS::MAKING {

struct Work {
  STRING::Hot note = "";
  Flag large = false;
  std::function<Flag()> turn;
  std::function<void()> land;
  std::function<void()> drop = nullptr;
};

auto begin(Whole document, Work work) -> Flag;

auto halt(Whole document) -> Flag;

namespace GET {

auto busy(Whole document) -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::MAKING
