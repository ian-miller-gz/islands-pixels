// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;
namespace QUANTIZE = PURE::QUANTIZE;
using PATTERNS::Kind;

constexpr STRING::Hot DIFFUSION = "convert.diffusion";
constexpr STRING::Hot STRENGTH = "convert.strength";
constexpr PATTERNS::Row PLAIN = {
  .id = "convert.patterns",
  .mark = "mark.bare",
  .tooltip = "convert.none.tooltip"};

constexpr Kind NOTHING = TOOLS::PATTERN::BANDS;
constexpr Kind ELSEWHERE = TOOLS::PATTERN::SMOOTH;

auto lit() -> Kind {
  const Numbers &now = numbers();
  const Kind kinds[] = {::NOTHING, now.kind, ::ELSEWHERE};
  return kinds[now.dither];
}

void taken(GUI::Handle page) {
  Numbers &now = numbers();
  const Kind stood = ::lit(), given = PATTERNS::turn(page, ::PLAIN, stood);
  if (GUI::GET::clicked(page, ::DIFFUSION)) now.dither = QUANTIZE::DIFFUSION;
  if (given == stood) return;
  now.dither = given == ::NOTHING ? QUANTIZE::NONE : QUANTIZE::ORDERED;
  if (given != ::NOTHING) now.kind = given;
}

}  // namespace

auto PIXELS::VIEWS::CONVERT::GET::dither() -> String {
  const STRING::Hot names[] = {
    "none", PATTERNS::name(numbers().kind), "diffusion"};
  return names[numbers().dither];
}

void PIXELS::VIEWS::CONVERT::dither(GUI::Handle page) {
  ::taken(page);
  const QUANTIZE::Dither dither = numbers().dither;
  light(page, ::DIFFUSION, dither == QUANTIZE::DIFFUSION);
  const Flag idle = dither == QUANTIZE::NONE || wear() == PURE::STAGES::ALL;
  Whole &strength = numbers().strengths[std::max(dither, QUANTIZE::ORDERED)];
  if (!idle)
    strength = Whole(
      std::clamp(
        NUMBER::given(page, ::STRENGTH, Integer(strength)), Integer{0},
        Integer{QUANTIZE::FULL}));
  NUMBER::write(
    page, {::STRENGTH, Integer(strength), 0, Integer{QUANTIZE::FULL}});
  CELLS::dim(page, ::STRENGTH, idle);
}
