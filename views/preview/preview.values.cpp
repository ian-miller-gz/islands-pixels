// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

struct Sizes {
  Whole upper = 0, lower = 0;
};

struct Kept {
  static auto get() -> Sizes {
    return {
      PREVIEW::GET::chosen(SPLIT::UPPER), PREVIEW::GET::chosen(SPLIT::LOWER)};
  }
  static void set(const Sizes &sizes) {
    PREVIEW::choose(SPLIT::UPPER, sizes.upper);
    PREVIEW::choose(SPLIT::LOWER, sizes.lower);
  }
  static void parts(Sizes &sizes, auto &visit) {
    constexpr Whole MOST = std::size(VIEWPORT::PREVIEW::SIZES);
    visit("upper", sizes.upper, VIEWPORT::PREVIEW::BEST, MOST);
    visit("lower", sizes.lower, VIEWPORT::PREVIEW::BEST, MOST);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("preview"));

}  // namespace
