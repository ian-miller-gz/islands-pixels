// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised.internal.hpp"
#include "raised.question.hpp"

namespace PIXELS::VIEWS::QUESTION {

constexpr STRING::Hot PAGE = "question";
constexpr STRING::Hot BUTTONS[] = {
  "question.first", "question.second", "question.third"};

auto size(const Question &question) -> GUI::Extent;

void lay(const Question &question);

auto turn(const RAISED::Press &press) -> Flag;

auto box() -> ROOM::Box;

void leave();

void enter();

}  // namespace PIXELS::VIEWS::QUESTION
