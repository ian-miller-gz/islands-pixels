// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

struct Kept {
  static auto get() -> Flag { return PICK::GET::aimed(); }
  static void set(Flag aimed) { PICK::choose(aimed); }
  static void parts(Flag &aimed, auto &visit) { visit("aimed", aimed, 0, 1); }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tool.pick"));

}  // namespace
