// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.reduce.gather.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::REDUCE;
using PICTURE::Channel;
using PICTURE::Colour;

auto rounded(std::uint64_t sum, std::uint64_t by) -> std::uint64_t {
  return (sum + by / 2) / by;
}

void laid(Work &work, Pass &pass, Whole share) {
  gather(
    pass, work, share,
    [levels = LIGHT::levels()](Whole, const Colour *pixels, Whole count) {
      return summed(
        pixels, count, levels, [](const Colour &pixel) { return pixel.alpha; });
    });
}

}  // namespace

auto PIXELS::CONVERT::REDUCE::edged(Colour colour, Flag soft) -> Colour {
  if (!soft) colour.alpha = colour.alpha < HARD ? 0 : PALETTE::WHOLE;
  return colour.alpha == 0 ? Colour{} : colour;
}

auto PIXELS::CONVERT::REDUCE::mean(const Sum &sum, Channel alpha) -> Colour {
  const auto channel = [&](std::uint64_t light) {
    return LIGHT::channel(LIGHT::Level(::rounded(light, sum.heft)));
  };
  return {channel(sum.red), channel(sum.green), channel(sum.blue), alpha};
}

void PIXELS::CONVERT::REDUCE::average(Work &work, Pass &pass, Flag soft) {
  read(
    work, pass, [&](Whole, Whole share) { ::laid(work, pass, share); },
    [&](Whole row) {
      const Whole tall = total(pass.down[row]);
      for (Whole at = 0; at < pass.sums.size(); ++at) {
        const Sum &sum = pass.sums[at];
        const Whole area = total(work.across[at]) * tall;
        const Channel alpha = Channel(::rounded(sum.alpha, area));
        pass.raster.pixels.push_back(
          alpha == 0 ? Colour{} : edged(mean(sum, alpha), soft));
      }
    });
}

void PIXELS::CONVERT::REDUCE::averaged(Work &work) {
  average(work, work.made, work.choice.soft);
}
