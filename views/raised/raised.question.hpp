// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised.hpp"

namespace PIXELS::VIEWS::QUESTION {

struct Question {
  String text;
  Vector<String> answers;
  Whole enter = 0;
};

void raise(
  STRING::Hot whose, const Question &question, const RAISED::Control &at);

auto taken(STRING::Hot whose) -> Whole;

namespace GET {

auto standing() -> STRING::Hot;

}  // namespace GET

}  // namespace PIXELS::VIEWS::QUESTION
