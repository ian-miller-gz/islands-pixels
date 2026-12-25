// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

struct Kept {
  static auto get() -> WAND::Choice { return WAND::GET::choice(); }
  static void set(const WAND::Choice &choice) { WAND::choose(choice); }
  static void parts(WAND::Choice &choice, auto &visit) {
    visit("tolerance", choice.tolerance, 0, TOOLS::FILL::MOST);
    visit("every", choice.every, 0, 1);
    visit("corners", choice.corners, 0, 1);
    visit("shown", choice.shown, 0, 1);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tool.wand"));

}  // namespace
