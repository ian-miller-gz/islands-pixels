// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../session.hpp"

namespace PIXELS::VIEWS::FILES {

void refused(const SESSION::FILING::Landed &landed);

auto named(const String &path) -> String;

}  // namespace PIXELS::VIEWS::FILES
