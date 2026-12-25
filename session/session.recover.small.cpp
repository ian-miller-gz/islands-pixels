// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <optional>
#include <utility>

#include "../composite.hpp"
#include "../work.hpp"
#include "session.recover.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::RECOVER;
namespace SMALL = COMPOSITE::SMALL;

constexpr Whole TILES = 64;

struct Drawing {
  Loading loading;
  std::optional<SMALL::Work> work;
  Vector<Byte> small;
};

auto turned(Drawing &drawing) -> Flag {
  if (!drawing.work) {
    if (!RECOVER::turn(drawing.loading)) return false;
    if (!drawing.loading.read) return true;
    drawing.work = SMALL::begin(std::move(drawing.loading.read->picture), SIDE);
    drawing.loading.read.reset();
  }
  if (!SMALL::turn(*drawing.work, ::TILES)) return false;
  drawing.small = SMALL::done(*drawing.work);
  drawing.work.reset();
  return true;
}

auto spent(Loading &loading) -> Flag {
  if (!JOURNAL::turn(*loading.reading, RECORDS)) return false;
  JOURNAL::Read read = JOURNAL::done(*loading.reading);
  if (!read.picture.layers.empty()) loading.read = std::move(read);
  loading.reading.reset();
  return true;
}

void landed(Drawing &drawing) {
  Standing &all = standing();
  all.drawing = false;
  const auto at =
    std::ranges::find(all.entries, drawing.loading.entry.file, &Entry::file);
  if (at == all.entries.end()) return;
  at->small = std::move(drawing.small);
  at->drawn = true;
}

}  // namespace

void PIXELS::SESSION::RECOVER::draw(Whole entry) {
  Standing &all = standing();
  if (all.drawing || entry >= all.entries.size()) return;
  const Entry &one = all.entries[entry];
  const Flag able =
    one.health != JOURNAL::NEWER && one.bytes <= PICTURED && !one.drawn;
  if (!able) return;
  all.drawing = true;
  const auto drawing = std::make_shared<Drawing>();
  drawing->loading.entry = one;
  WORK::SAVES::ask(
    {.turn = [drawing] { return ::turned(*drawing); },
     .land = [drawing] { ::landed(*drawing); },
     .drop = nullptr});
}

auto PIXELS::SESSION::RECOVER::turn(Loading &loading) -> Flag {
  if (loading.reading) return ::spent(loading);
  Vector<Byte> bytes;
  const String place = GUARD::GET::folder() + "/" + loading.entry.file;
  if (DISK::read(place, bytes, JOURNAL::LARGEST) != DISK::DONE) return true;
  loading.reading =
    std::make_shared<JOURNAL::Reading>(JOURNAL::open(std::move(bytes)));
  return false;
}
