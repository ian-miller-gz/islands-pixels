// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::EXPORT {

constexpr STRING::Hot NAME = "export", WRITE = "export.write";

struct Standing {
  Whole document = 0;
  String folder, name;
  Whole scale = 1;
};

auto standing() -> Standing &;

auto stands() -> Flag;

auto begun(Whole document) -> Standing;

void path(GUI::Handle page);

void write(GUI::Handle page);

void chosen();

void landed();

}  // namespace PIXELS::VIEWS::EXPORT
