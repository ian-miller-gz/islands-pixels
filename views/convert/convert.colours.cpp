// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;
namespace STAGES = PURE::STAGES;
namespace QUANTIZE = PURE::QUANTIZE;

constexpr STRING::Hot CELL = "convert.colours", BUTTON = "convert.palette";

constexpr std::pair<STRING::Hot, STAGES::Wear> SHOWN[] = {
  {CELL, STAGES::COUNT},
  {"convert.colours.bar", STAGES::COUNT},
  {"convert.colours.name", STAGES::COUNT},
  {BUTTON, STAGES::CHOSEN}};

constexpr STRING::Hot WEARS[] = {
  "convert.count", "convert.chosen", "convert.all"};

}  // namespace

auto PIXELS::VIEWS::CONVERT::wear() -> STAGES::Wear {
  const Flag bare =
    numbers().wear == STAGES::CHOSEN && palette().swatches.empty();
  return bare ? STAGES::COUNT : numbers().wear;
}

void PIXELS::VIEWS::CONVERT::colours(GUI::Handle page) {
  Numbers &now = numbers();
  for (Whole one = 0; one < std::size(::WEARS); ++one)
    if (GUI::GET::clicked(page, ::WEARS[one])) now.wear = STAGES::Wear(one);
  for (Whole one = 0; one < std::size(::WEARS); ++one)
    light(page, ::WEARS[one], one == Whole(wear()));
  now.count = Whole(
    std::clamp(
      NUMBER::given(page, ::CELL, Integer(now.count), NUMBER::RISING),
      Integer{QUANTIZE::LEAST}, Integer{QUANTIZE::MOST}));
  NUMBER::write(
    page, {::CELL, Integer(now.count), Integer{QUANTIZE::LEAST},
           Integer{QUANTIZE::MOST}, NUMBER::RISING});
  for (const auto &[id, worn] : ::SHOWN)
    GUI::set(page, id, GUI::Visibility{wear() == worn});
}
