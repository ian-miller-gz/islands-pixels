// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.track.hpp"

void PIXELS::JOURNAL::begin(Track &track, Whole standing) {
  track = {true, {}, 0, standing};
}

void PIXELS::JOURNAL::step(Track &track, Whole number, Whole base) {
  Vector<Whole> &numbers = track.numbers;
  numbers.resize(track.done);
  numbers.push_back(number);
  if (base > track.base) {
    track.base = base;
    numbers.erase(numbers.begin(), std::ranges::upper_bound(numbers, base));
  }
  track.done = numbers.size();
}

auto PIXELS::JOURNAL::walk(Track &track, Whole standing) -> Flag {
  if (!track.begun) return false;
  const Vector<Whole> &numbers = track.numbers;
  const auto found = std::ranges::lower_bound(numbers, standing);
  const Flag stands = found != numbers.end() && *found == standing;
  if (!stands && standing != track.base) return false;
  track.done = stands ? Whole(found - numbers.begin()) + 1 : 0;
  return true;
}

auto PIXELS::JOURNAL::standing(const Track &track) -> Whole {
  return track.done == 0 ? track.base : track.numbers[track.done - 1];
}
