// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../cartridge.hpp"
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace VALUES = SESSION::VALUES;

struct Switch {
  STRING::Hot id = "", key = "";
};
constexpr Switch SWITCHES[] = {
  {"settings.wheel", "wheel"}, {"settings.outline", "outline"}};

void turned(GUI::Handle page) {
  for (const auto &[id, key] : ::SWITCHES) {
    const VALUES::Row *row = VALUES::GET::row(key);
    if (row == nullptr) continue;
    const Flag stands = row->get(NONE) == VALUES::YES;
    const Flag on = CELLS::ticked(page, id, stands);
    if (on != stands) static_cast<void>(row->set(NONE, VALUES::affirmed(on)));
    CELLS::tick(page, id, on);
  }
}

const Flag filed = SETTINGS::offer(
  {.name = "canvas",
   .rank = SETTINGS::CANVAS,
   .first = "settings.wheel",
   .turn = ::turned});

}  // namespace
