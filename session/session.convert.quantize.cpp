// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <utility>

#include "session.convert.internal.hpp"

namespace {
using namespace PIXELS;
using SESSION::CONVERT::Making;
using SESSION::CONVERT::Wanted;
namespace COLOURS = CONVERT::COLOURS;
namespace QUANTIZE = CONVERT::QUANTIZE;

constexpr Whole ROWS = 16;

struct Quantizing {
  Wanted wanted;
  CONVERT::Held source;
  Whole stage = 0, row = 0;
  COLOURS::Colours colours;
  QUANTIZE::Making palette;
  QUANTIZE::Matching matching;
};

auto counted(Quantizing &work) -> Flag {
  const auto &[w, h, pixels] = *work.source;
  const Whole rows = std::min(::ROWS, h - work.row);
  COLOURS::add(work.colours, pixels.data() + work.row * w, rows * w);
  work.row += rows;
  if (work.row < h) return false;
  work.palette = QUANTIZE::make(work.colours, work.wanted.count);
  work.colours = {};
  return true;
}

auto chosen(Quantizing &work) -> Flag {
  if (!QUANTIZE::turn(work.palette)) return false;
  work.wanted.palette.swatches = QUANTIZE::done(work.palette).swatches;
  work.palette = {};
  return true;
}

auto begun(Quantizing &work) -> Flag {
  work.matching = QUANTIZE::match(
    std::move(work.source), work.wanted.palette, work.wanted.choice);
  return true;
}

auto matched(Quantizing &work) -> Flag {
  return QUANTIZE::turn(work.matching, 1);
}

constexpr Flag (*STAGES[])(Quantizing &) = {counted, chosen, begun, matched};
constexpr Whole GIVEN = 2;

auto turned(Quantizing &work, Making &making) -> Flag {
  if (making.flat) work.source = std::move(making.flat);
  if (::STAGES[work.stage](work)) ++work.stage;
  if (work.stage < std::size(::STAGES)) return false;
  making.made =
    CONVERT::picture(QUANTIZE::done(work.matching), work.wanted.palette);
  work.matching = {};
  return true;
}

}  // namespace

auto PIXELS::SESSION::CONVERT::quantize(
  Whole document, const Wanted &wanted, const String &unnamed) -> Answer {
  Quantizing work;
  work.wanted = wanted;
  work.stage = wanted.count == 0 ? ::GIVEN : 0;
  return ask(
    document, unnamed, [work = std::move(work)](Making &making) mutable {
      return ::turned(work, making);
    });
}
