// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../disk.hpp"
#include "recolour.internal.hpp"

auto PIXELS::VIEWS::RECOLOUR::now() -> Moment {
  return {TEXTURE::GET::frame(), DISK::GET::clock()};
}

auto PIXELS::VIEWS::RECOLOUR::spent(const Moment &since) -> Spent {
  const auto [frame, seconds] = now();
  return {frame - since.frame, seconds - since.seconds};
}

auto PIXELS::VIEWS::RECOLOUR::times() -> Times & {
  static Times times;
  return times;
}
