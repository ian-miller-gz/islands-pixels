// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "convert.hpp"

namespace {
namespace LIBRARY = PIXELS::SESSION::LIBRARY;
}  // namespace

auto PIXELS::VIEWS::CONVERT::rowed(Whole row)
  -> const PIXELS::PALETTE::Palette & {
  return row == 0 ? MAKER::GET::image().palette
                  : ::LIBRARY::GET::offers()[row - 1].palette;
}

auto PIXELS::VIEWS::CONVERT::counted() -> Whole {
  return ::LIBRARY::GET::offers().size() + 1;
}

auto PIXELS::VIEWS::CONVERT::standing() -> Whole {
  const Flag bare = numbers().palette.empty() && rowed(0).swatches.empty();
  const String &name = bare ? PIXELS::PALETTE::ramps().name : numbers().palette;
  for (Whole row = 1; row < counted(); ++row)
    if (!name.empty() && rowed(row).name == name) return row;
  return 0;
}

auto PIXELS::VIEWS::CONVERT::called(Whole row) -> String {
  const String &name = rowed(row).name;
  return name.empty() ? PIXELS::TEXT::get("swatches.given") : name;
}

auto PIXELS::VIEWS::CONVERT::palette() -> const PIXELS::PALETTE::Palette & {
  return rowed(standing());
}

auto PIXELS::VIEWS::CONVERT::GET::palette() -> String {
  return CONVERT::palette().swatches.empty() ? String() : called(standing());
}
