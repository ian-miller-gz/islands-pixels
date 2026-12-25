// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cartridge/interface.hpp>
#include <logger.hpp>

#include "cartridge.hpp"
#include "commands.hpp"
#include "palette.hpp"
#include "session.hpp"
#include "text.hpp"
#include "views.hpp"
#include "work.hpp"

namespace PIXELS {
namespace {

constexpr STRING::Hot CATEGORY = "~/pixels";

auto initialize(STRING::Hot assets) -> Status {
  if (const Status refused = PIXELS::TEXT::open(assets)) {
    LOGGER::get(CATEGORY).error("catalogue refused");
    return refused;
  }
  if (const Status refused = PIXELS::PALETTE::LIBRARY::open(assets)) {
    LOGGER::get(CATEGORY).error("palettes refused");
    return refused;
  }
  PIXELS::SESSION::VALUES::read();
  PIXELS::SESSION::KEPT::read();
  return PIXELS::VIEWS::open(assets);
}

void frame() {
  PIXELS::WORK::ACTS::turn();
  PIXELS::WORK::SAVES::turn();
  PIXELS::SESSION::CONVERT::turn();
  PIXELS::VIEWS::frame();
  PIXELS::SESSION::GUARD::turn();
  PIXELS::SESSION::VALUES::turn();
}

void close() {
  PIXELS::WORK::ACTS::close();
  PIXELS::SESSION::CONVERT::close();
  PIXELS::SESSION::VALUES::close();
  PIXELS::SESSION::KEPT::finish();
  PIXELS::WORK::SAVES::finish();
  PIXELS::SESSION::GUARD::finish();
  PIXELS::VIEWS::close();
}

const CARTRIDGE::Interface interface = {
  .version = CARTRIDGE::VERSION,
  .manifest = "cartridges/pixels/manifest.yaml",
  .initialize = initialize,
  .frame = frame,
  .close = close,
  .commands = COMMANDS::table};

}  // namespace
}  // namespace PIXELS

extern "C" auto cartridge() -> const CARTRIDGE::Interface& {
  return PIXELS::interface;
}
