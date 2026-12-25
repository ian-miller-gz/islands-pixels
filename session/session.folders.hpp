// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::SESSION::FOLDERS {

enum Use { OPEN, SAVE, EXPORT, IMPORT };

auto get(Use use) -> String;

auto standing(Use use) -> String;

void set(Use use, const String &path);

}  // namespace PIXELS::SESSION::FOLDERS
