// SPDX-License-Identifier: AGPL-3.0-or-later
#include "split.seat.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PIXELS::VIEWS;
using ROOM::Box;

auto most(const Box &whole) -> Float {
  return std::floor(whole.h - SPLIT::BAR - SPLIT::SHALLOW);
}

}  // namespace

auto PIXELS::VIEWS::SPLIT::whole(const Box &window, Float top, Float given)
  -> Box {
  const Float east = window.w - ROOM::AIR - given;
  const Float foot = window.h - ROOM::AIR - ROOM::FOOT;
  return {
    ROOM::WEST, top, std::max(east - ROOM::WEST, 0.0f),
    std::max(foot - top, 0.0f)};
}

auto PIXELS::VIEWS::SPLIT::roomy(const Box &whole) -> Flag {
  return ::most(whole) >= SHALLOW;
}

auto PIXELS::VIEWS::SPLIT::asked(const Box &whole, Float share) -> Float {
  const Float deep = std::round(share * whole.h);
  if (!roomy(whole) || !(deep >= SHALLOW)) return 0.0f;
  return std::min(deep, ::most(whole));
}

auto PIXELS::VIEWS::SPLIT::held(const Box &whole, Float share) -> Float {
  if (!roomy(whole)) return 0.0f;
  return std::clamp(std::round(share * whole.h), SHALLOW, ::most(whole));
}

auto PIXELS::VIEWS::SPLIT::parted(const Box &whole, Float deep) -> Parts {
  const Float foot = whole.y + whole.h;
  const Float bar = std::max(foot - deep - BAR, whole.y);
  return {
    {whole.x, whole.y, whole.w, bar - whole.y},
    {whole.x, bar, whole.w, BAR},
    {whole.x, foot - deep, whole.w, deep}};
}

auto PIXELS::VIEWS::SPLIT::body(const Box &region) -> Box {
  return {region.x, region.y + HEAD, region.w, std::max(region.h - HEAD, 0.0f)};
}
