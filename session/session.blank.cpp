// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.blank.hpp"

#include <algorithm>

#include "session.values.held.hpp"

namespace {
using namespace PIXELS;

PICTURE::Size kept = {64, 64};

struct Blank {
  static auto get() -> PICTURE::Size { return ::kept; }
  static void set(PICTURE::Size size) { ::kept = size; }
  static void parts(PICTURE::Size &size, auto &visit) {
    visit("width", size.w, 1, PICTURE::MOST);
    visit("height", size.h, 1, PICTURE::MOST);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Blank>("new"));

}  // namespace

void PIXELS::SESSION::BLANK::size(PICTURE::Size size) {
  ::kept = {
    std::clamp(size.w, Whole{1}, PICTURE::MOST),
    std::clamp(size.h, Whole{1}, PICTURE::MOST)};
}

auto PIXELS::SESSION::BLANK::GET::size() -> PICTURE::Size { return ::kept; }
