// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <string_view>

#include "palette.hpp"

namespace PIXELS::PALETTE::NAMES {

auto typed(const String &text) -> String;

auto clean(const String &text) -> String;

auto next(const Vector<String> &names, std::string_view stem) -> String;

auto free(const Vector<String> &names, const String &wanted) -> String;

auto before(const String &one, const String &two) -> Flag;

auto folded(String text) -> String;

}  // namespace PIXELS::PALETTE::NAMES
