// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.select.hpp"

namespace {
using namespace PIXELS;
using PICTURE::Mask;
using Joined = auto (*)(const Mask &standing, const Mask &made) -> Mask;

const Joined JOINED[] = {
  [](const Mask &, const Mask &made) { return made; }, PICTURE::added,
  PICTURE::less, PICTURE::both};

}  // namespace

auto PIXELS::TOOLS::SELECT::joined(
  const Mask &standing, const Mask &made, Join join) -> Mask {
  return ::JOINED[join](standing, made);
}

auto PIXELS::TOOLS::SELECT::rest(const Mask &standing, PICTURE::Size size)
  -> Mask {
  return PICTURE::rest(standing.size == size ? standing : Mask{size, {}});
}
