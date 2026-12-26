// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::FILING {

constexpr STRING::Hot NAME = "file";
constexpr RAISED::Control DOOR = {"pixels", "door.file"};

void open();

void save(Whole document);

void ask(Whole document);

void ask(Whole document, const String &path);

void over(Whole document, const String &path);

void chosen();

void landed();

void working();

}  // namespace PIXELS::VIEWS::FILING
