// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "marquee.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::VALUES::parted;
using TOOLS::SELECT::Rule;

template <const STRING::Hot &TOOL>
struct Kept {
  static auto get() -> Rule { return MARQUEE::rule(TOOL); }
  static void set(const Rule &rule) { MARQUEE::rule(TOOL) = rule; }
  static void parts(Rule &rule, auto &visit) {
    visit("square", rule.square, 0, 1);
    visit("centred", rule.centred, 0, 1);
    visit("snapped", rule.snapped, 0, 1);
    visit("fixed", rule.fixed, 0, 1);
    visit("width", rule.size.w, 1, PICTURE::MOST);
    visit("height", rule.size.h, 1, PICTURE::MOST);
  }
};

struct Joined {
  static auto get() -> SELECTION::Join { return SELECTION::GET::join(); }
  static void set(SELECTION::Join join) { SELECTION::choose(join); }
  static void parts(SELECTION::Join &join, auto &visit) {
    visit("join", join, TOOLS::SELECT::NEW, TOOLS::SELECT::INTERSECT);
  }
};

const Flag filed =
  SESSION::VALUES::offer(parted<::Kept<MARQUEE::BOX>>("tool.marquee")) &&
  SESSION::VALUES::offer(parted<::Kept<MARQUEE::ELLIPSE>>("tool.elliptical")) &&
  SESSION::VALUES::offer(parted<::Joined>("selection"));

}  // namespace
