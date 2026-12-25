// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.quantize.choose.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT::QUANTIZE;
using PALETTE::OKLAB::Lane;
using PALETTE::OKLAB::LANES;
using PALETTE::OKLAB::Lights;

auto lit(const std::array<PALETTE::Colour, LANES> &colours) -> Lights {
  Lights lights;
  for (Whole lane = 0; lane < LANES; ++lane) {
    const auto [red, green, blue] = PALETTE::LIGHT::light(colours[lane]);
    lights.red[lane] = red;
    lights.green[lane] = green;
    lights.blue[lane] = blue;
  }
  return lights;
}

auto sought(const Lane &light, const Lane &missed, Float share) -> Lane {
  Lane sought;
  for (Whole lane = 0; lane < LANES; ++lane)
    sought[lane] = light[lane] + missed[lane] * share;
  for (Float &sum : sought) sum = sum < 0.0f ? 0.0f : sum;
  for (Float &sum : sought) sum = sum > 1.0f ? 1.0f : sum;
  return sought;
}

void miss(
  Lights &missed, const Lights &lights, const PALETTE::LIGHT::Light *worn,
  const Places &places) {
  auto &[red, green, blue] = missed;
  for (Whole lane = 0; lane < LANES; ++lane) {
    const PALETTE::LIGHT::Light &light = worn[places[lane]];
    red[lane] = red[lane] + lights.red[lane] - light.red;
    green[lane] = green[lane] + lights.green[lane] - light.green;
    blue[lane] = blue[lane] + lights.blue[lane] - light.blue;
  }
}

void sort(Chosen &first, Chosen &second) {
  const Chosen one = first, other = second;
  for (Whole lane = 0; lane < LANES; ++lane)
    first[lane] = one[lane] < other[lane] ? one[lane] : other[lane];
  for (Whole lane = 0; lane < LANES; ++lane)
    second[lane] = one[lane] < other[lane] ? other[lane] : one[lane];
}

void sort(Choices &choices) {
  for (Whole last = choices.size(); last > 1; --last)
    for (Whole at = 1; at < last; ++at) ::sort(choices[at - 1], choices[at]);
}

}  // namespace

void PIXELS::CONVERT::QUANTIZE::choose(
  Matching &matching, const std::array<PALETTE::Colour, LANES> &colours,
  Choices &choices) {
  const Float share = matching.strength;
  const Lights lights = ::lit(colours);
  Lights missed;
  choices.resize(matching.levels);
  for (Chosen &chosen : choices) {
    const Places places = nearest(
      matching.grid, PALETTE::OKLAB::labs(
                       {::sought(lights.red, missed.red, share),
                        ::sought(lights.green, missed.green, share),
                        ::sought(lights.blue, missed.blue, share)}));
    ::miss(missed, lights, matching.lights.data(), places);
    for (Whole lane = 0; lane < LANES; ++lane)
      chosen[lane] = PALETTE::Channel(places[lane]);
  }
  ::sort(choices);
}
