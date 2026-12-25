// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "views.ants.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace VALUES = SESSION::VALUES;

const Flag filed = VALUES::offer(
  VALUES::flagged<ANTS::GET::moving, ANTS::moving>("outline", true));

}  // namespace
