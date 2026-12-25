// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "move.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

struct Kept {
  static auto get() -> MOVE::Choice { return MOVE::choice(); }
  static void set(const MOVE::Choice &choice) { MOVE::choice() = choice; }
  static void parts(MOVE::Choice &choice, auto &visit) {
    visit("outline", choice.outline, 0, 1);
    visit("cover", choice.cover, 0, 1);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tool.move"));

}  // namespace
