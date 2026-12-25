// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "gradient.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace RAMPS = TOOLS::GRADIENT;

struct Kept {
  static auto get() -> GRADIENT::Choice { return GRADIENT::GET::choice(); }
  static void set(const GRADIENT::Choice &choice) { GRADIENT::choose(choice); }
  static void parts(GRADIENT::Choice &choice, auto &visit) {
    visit("form", choice.form, RAMPS::LINEAR, RAMPS::RADIAL);
    visit("pattern", choice.pattern, 0, TOOLS::PATTERN::KINDS - 1);
    visit("steps", choice.steps, RAMPS::LEAST, RAMPS::MOST);
    visit("region", choice.region, 0, 1);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tool.gradient"));

}  // namespace
