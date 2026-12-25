// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdint>

#include "composite.sheet.hpp"
#include "composite.solid.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using COMPOSITE::Sheet;
using namespace COMPOSITE::MIXES;

constexpr double HALF = 0.5 + 1e-11;

template <Mix mix>
auto mixed(Colour top, Colour under, Whole above) -> Colour {
  const Whole below = (PAIR - above) * under.alpha;
  const Whole whole = above * BYTE + below;
  const double part = 1.0 / double(whole * BYTE);
  const auto channel = [&](Channel one, Channel other) {
    const Whole laid =
      (BYTE - under.alpha) * BYTE * one + under.alpha * mix(one, other);
    return Channel(
      double(std::int64_t(above * laid + below * BYTE * other)) * part + HALF);
  };
  return {
    channel(top.red, under.red), channel(top.green, under.green),
    channel(top.blue, under.blue), Channel((whole + PAIR / 2) / PAIR)};
}

template <Mix mix>
auto over(Colour top, Colour under, Channel opacity) -> Colour {
  const Whole above = Whole(top.alpha) * opacity;
  if (above == 0) return under;
  if (mix == normal && above == PAIR) return top;
  if (above == PAIR && under.alpha == BYTE) return opaque<mix>(top, under);
  if (under.alpha != 0) return mixed<mix>(top, under, above);
  top.alpha = Channel((above + BYTE / 2) / BYTE);
  return top.alpha == 0 ? Colour{} : top;
}

template <Mix mix>
void spread(Pixels &under, const Sheet &sheet) {
  const Pixels &top = *sheet.tile;
  if (sheet.opacity == PALETTE::WHOLE && solid(top) && solid(under))
    return solidly<mix>(under, top);
  for (Whole place = 0; place < under.size(); ++place)
    under[place] = over<mix>(top[place], under[place], sheet.opacity);
}

struct Kernel {
  auto (*pixel)(Colour, Colour, Channel) -> Colour = nullptr;
  void (*tile)(Pixels &, const Sheet &) = nullptr;
};

template <Mix mix>
constexpr Kernel KERNEL = {over<mix>, spread<mix>};

constexpr Kernel KERNELS[] = {KERNEL<normal>, KERNEL<multiply>,
                              KERNEL<screen>, KERNEL<overlay>,
                              KERNEL<darken>, KERNEL<lighten>};

}  // namespace

auto PIXELS::COMPOSITE::laid(
  Colour top, Colour under, Blend blend, Channel opacity) -> Colour {
  return ::KERNELS[blend].pixel(top, under, opacity);
}

void PIXELS::COMPOSITE::lay(Pixels &under, const Sheet &sheet) {
  ::KERNELS[sheet.blend].tile(under, sheet);
}
