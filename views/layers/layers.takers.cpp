// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LAYERS::Press;
using LAYERS::Taker;

auto filed() -> Vector<Taker> & {
  static Vector<Taker> rows;
  return rows;
}

auto escaped() -> Flag { return LAYERS::drop() || LAYERS::HOLD::drop(); }

auto stood() -> Flag {
  return *LAYERS::GET::taker() != '\0' || LAYERS::HOLD::stands();
}

const Flag stepped = STEPS::offer(
  STEPS::Step{
    .name = LAYERS::NAME,
    .rank = STEPS::PULL,
    .escape = ::escaped,
    .stands = ::stood});

}  // namespace

auto PIXELS::VIEWS::LAYERS::offer(const Taker &taker) -> Flag {
  const auto named = [](const Taker &one) {
    return std::string_view(one.name);
  };
  Vector<Taker> &rows = ::filed();
  rows.insert(std::ranges::upper_bound(rows, named(taker), {}, named), taker);
  return true;
}

auto PIXELS::VIEWS::LAYERS::taken(const Press &press) -> const Taker * {
  const auto found = std::ranges::find_if(
    ::filed(), [&](const Taker &one) { return one.wants(press); });
  return found == ::filed().end() ? nullptr : &*found;
}

void PIXELS::VIEWS::LAYERS::clicked(const Press &press) {
  if (press.cell == CROSS) remove(press.document, press.layer);
  if (press.cell == TITLE || press.cell == THUMB)
    aim(press.document, press.layer);
}
