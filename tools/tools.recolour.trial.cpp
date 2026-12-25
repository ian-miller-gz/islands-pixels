// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <tuple>
#include <utility>

#include "tools.recolour.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::RECOLOUR::Found;
using TOOLS::RECOLOUR::Laid;
using TOOLS::RECOLOUR::Seat;
using TOOLS::RECOLOUR::Trial;

auto stale(const Laid &laid, Colour colour) -> Flag {
  return laid.open && (!laid.tile || laid.colour != colour);
}

auto near(const Trial &trial, const Vector<Window> &seen) -> Vector<Whole> {
  const Picture &picture = trial.found->picture;
  Vector<Whole> near;
  for (const Window &window : seen)
    for (const Whole tile : met(picture.size, window))
      for (const Seat &seat :
           std::ranges::equal_range(trial.found->seats, tile, {}, &Seat::tile))
        if (
          picture.layers[seat.layer].facts.shown &&
          ::stale(trial.laid[seat.wearer], trial.colour))
          near.push_back(seat.wearer);
  std::ranges::sort(near);
  near.erase(std::unique(near.begin(), near.end()), near.end());
  return near;
}

auto far(const Trial &trial, const Vector<Whole> &near) -> Vector<Whole> {
  Vector<Whole> stale, far;
  for (Whole at = 0; at < trial.laid.size(); ++at)
    if (::stale(trial.laid[at], trial.colour)) stale.push_back(at);
  std::ranges::set_difference(stale, near, std::back_inserter(far));
  return far;
}

void oldest(Vector<Whole> &wearers, const Trial &trial, Whole most) {
  if (wearers.size() <= most) return;
  const auto end = wearers.begin() + Integer(most);
  std::ranges::partial_sort(wearers, end, {}, [&](Whole at) {
    return std::tuple(trial.laid[at].when, at);
  });
  wearers.erase(end, wearers.end());
}

void placed(Trial &trial, const Vector<Whole> &made) {
  const Found &found = *trial.found;
  Vector<Vector<Patch>> patches(trial.picture.layers.size());
  for (const Whole wearer : made)
    for (const Whole place : std::ranges::equal_range(
           found.places, wearer, {},
           [&](Whole seat) { return found.seats[seat].wearer; }))
      patches[found.seats[place].layer].push_back(
        {found.seats[place].tile, trial.laid[wearer].tile});
  for (Whole layer = 0; layer < patches.size(); ++layer) {
    Tiles &tiles = trial.picture.layers[layer].tiles;
    if (!patches[layer].empty()) tiles = with(tiles, patches[layer]);
  }
}

}  // namespace

auto PIXELS::TOOLS::RECOLOUR::begin(std::shared_ptr<const Found> found)
  -> Trial {
  Trial trial{.found = found, .laid = {}, .picture = found->picture};
  for (const Wearer &wearer : found->wearers)
    trial.laid.push_back({.open = wearer.open});
  return trial;
}

auto PIXELS::TOOLS::RECOLOUR::turn(
  Trial &trial, Colour colour, const Vector<Window> &seen, Whole tiles)
  -> Flag {
  if (std::exchange(trial.colour, colour) == colour && trial.whole) return true;
  Vector<Whole> made = ::near(trial, seen);
  const Whole left = tiles - std::min(tiles, made.size());
  ::oldest(made, trial, tiles);
  Vector<Whole> rest = left == 0 ? Vector<Whole>() : ::far(trial, made);
  trial.whole = left != 0 && rest.size() <= left;
  ::oldest(rest, trial, left);
  made.insert(made.end(), rest.begin(), rest.end());
  ++trial.turns;
  for (const Whole at : made)
    trial.laid[at] = {
      true, tile(trial.found->wearers[at], colour), colour, trial.turns};
  if (!made.empty()) ::placed(trial, made);
  return trial.whole;
}
