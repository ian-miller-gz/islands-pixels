// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.hsv.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PIXELS::PALETTE;
using HSV::Mix;

constexpr Float THIRD = HSV::ROUND / 3.0f, SIXTH = HSV::ROUND / 6.0f;

auto held(Float part) -> Float { return std::clamp(part, 0.0f, 1.0f); }

auto full(Float hue, Float own) -> Float {
  const Float apart = std::abs(std::remainder(hue - own, HSV::ROUND));
  return ::held(2.0f - apart / ::SIXTH);
}

auto byte(Float part) -> Channel {
  return Channel(std::lround(::held(part) * Float(WHOLE)));
}

auto hued(Colour colour, Integer most, Integer range) -> Float {
  const Integer red = colour.red, green = colour.green, blue = colour.blue;
  const auto from = [range](Float own, Integer ahead, Integer behind) {
    const Float hue = own + ::SIXTH * Float(ahead - behind) / Float(range);
    return hue < 0.0f ? hue + HSV::ROUND : hue;
  };
  if (red == most) return from(0.0f, green, blue);
  if (green == most) return from(::THIRD, blue, red);
  return from(2.0f * ::THIRD, red, green);
}

}  // namespace

auto PIXELS::PALETTE::HSV::colour(const Mix &mix, Channel alpha) -> Colour {
  const auto channel = [&mix](Float own) {
    const Float part = ::full(mix.hue, own);
    return ::byte((1.0f - mix.saturation * (1.0f - part)) * mix.value);
  };
  return {channel(0.0f), channel(::THIRD), channel(2.0f * ::THIRD), alpha};
}

auto PIXELS::PALETTE::HSV::mix(Colour colour, const Mix &kept) -> Mix {
  const auto [least, most] =
    std::minmax({colour.red, colour.green, colour.blue});
  if (most == 0) return {kept.hue, kept.saturation, 0.0f};
  const Integer range = most - least;
  const Float value = Float(most) / Float(WHOLE);
  if (range == 0) return {kept.hue, 0.0f, value};
  return {::hued(colour, most, range), Float(range) / Float(most), value};
}

auto PIXELS::PALETTE::HSV::square(Float across, Float down, const Mix &mix)
  -> Mix {
  return {mix.hue, ::held(across), 1.0f - ::held(down)};
}

auto PIXELS::PALETTE::HSV::degrees(const Mix &mix) -> Whole {
  return Whole(std::lround(mix.hue)) % Whole(ROUND);
}

auto PIXELS::PALETTE::HSV::percent(Float part) -> Whole {
  return Whole(std::lround(::held(part) * HUNDRED));
}
