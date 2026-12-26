// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.library.hpp"

#include <algorithm>
#include <iterator>

#include "session.shelf.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using LIBRARY::Group;
using LIBRARY::Offer;

constexpr Whole ENDS[] = {4, 8, 16, 32};

struct Shown {
  Vector<Offer> offers;
  Whole turns = NONE;
};

auto grouped(const PALETTE::Palette &palette) -> Group {
  if (!palette.machine.empty()) return LIBRARY::MACHINES;
  const auto end = std::ranges::lower_bound(::ENDS, palette.swatches.size());
  return Group(LIBRARY::FOUR + (end - std::begin(::ENDS)));
}

auto gathered() -> Vector<Offer> {
  Vector<Offer> offers, own;
  for (const PALETTE::Palette &one : PALETTE::LIBRARY::GET::palettes())
    offers.push_back({::grouped(one), {}, one});
  for (const auto &[file, palette] : SHELF::GET::entries())
    if (!std::ranges::contains(offers, palette, &Offer::palette))
      own.push_back({LIBRARY::OWN, file, palette});
  std::ranges::stable_sort(offers, {}, &Offer::group);
  offers.insert(offers.begin(), own.begin(), own.end());
  return offers;
}

}  // namespace

auto PIXELS::SESSION::LIBRARY::GET::turns() -> Whole {
  return SHELF::GET::turns();
}

auto PIXELS::SESSION::LIBRARY::GET::offers() -> const Vector<Offer> & {
  static Shown shown;
  if (shown.turns != turns()) shown = {::gathered(), turns()};
  return shown.offers;
}

auto PIXELS::SESSION::LIBRARY::free(const String &name) -> String {
  Vector<String> names;
  for (const Offer &offer : GET::offers()) names.push_back(offer.palette.name);
  return PALETTE::NAMES::free(names, name);
}

auto PIXELS::SESSION::LIBRARY::found(const PALETTE::Palette &palette) -> Whole {
  const PALETTE::Palette wanted = PALETTE::FILING::normal(palette);
  const Vector<Offer> &offers = GET::offers();
  const auto at = std::ranges::find(offers, wanted, &Offer::palette);
  return at == offers.end() ? NONE : Whole(at - offers.begin());
}

auto PIXELS::SESSION::LIBRARY::own(const String &name) -> const Offer * {
  for (const Offer &offer : GET::offers())
    if (offer.group == OWN && offer.palette.name == name) return &offer;
  return nullptr;
}
