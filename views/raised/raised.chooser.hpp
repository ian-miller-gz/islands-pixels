// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised.hpp"

namespace PIXELS::VIEWS::CHOOSER {

enum Mode { OPEN, SAVE };

struct Ask {
  Mode mode = OPEN;
  String folder;
  String name;
  String ending;
};

void raise(STRING::Hot whose, const Ask &ask, const RAISED::Control &at);

auto taken(STRING::Hot whose, String &path) -> Flag;

namespace GET {

auto standing() -> STRING::Hot;

}  // namespace GET

}  // namespace PIXELS::VIEWS::CHOOSER
