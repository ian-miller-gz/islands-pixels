// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.gradient.hpp"

namespace {
using namespace PIXELS;
using PALETTE::OKLAB::Lab;
using PICTURE::Colour;

struct Weighed {
  Lab lab;
  Float alpha = 0.0f;
};

auto weighed(Colour colour) -> Weighed {
  const Lab lab = PALETTE::OKLAB::lab(PALETTE::LIGHT::light(colour));
  const Float alpha = Float(colour.alpha);
  return {{lab.l * alpha, lab.a * alpha, lab.b * alpha}, alpha};
}

auto mixed(const Weighed &one, const Weighed &other, Float part) -> Colour {
  const auto mean = [part](Float from, Float to) {
    return from + (to - from) * part;
  };
  const Float alpha = mean(one.alpha, other.alpha);
  const auto whole = PALETTE::Channel(std::lround(alpha));
  if (whole == 0) return {};
  const Lab lab = {
    mean(one.lab.l, other.lab.l) / alpha, mean(one.lab.a, other.lab.a) / alpha,
    mean(one.lab.b, other.lab.b) / alpha};
  return PALETTE::LIGHT::colour(PALETTE::OKLAB::light(lab), whole);
}

auto counted(const TOOLS::GRADIENT::Choice &choice) -> Whole {
  using namespace TOOLS::GRADIENT;
  if (choice.pattern == TOOLS::PATTERN::SMOOTH) return SMOOTH;
  return std::clamp(choice.steps, LEAST, MOST);
}

auto kept(Colour colour) -> Colour {
  return colour.alpha == 0 ? Colour{} : colour;
}

}  // namespace

auto PIXELS::TOOLS::GRADIENT::ramp(
  const Ends &ends, const Choice &choice, Colour first, Colour second) -> Ramp {
  Ramp ramp{ends, choice, Vector<Colour>(::counted(choice))};
  const Whole last = ramp.colours.size() - 1;
  const Weighed from = ::weighed(first), to = ::weighed(second);
  for (Whole at = 1; at < last; ++at)
    ramp.colours[at] = ::mixed(from, to, Float(at) / Float(last));
  ramp.colours.front() = ::kept(first);
  ramp.colours.back() = ::kept(second);
  return ramp;
}
