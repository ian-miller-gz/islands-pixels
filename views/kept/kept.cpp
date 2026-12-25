// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <metrics.hpp>

#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "kept", SPAN = "pixels.kept";
constexpr Whole ARRIVED = 10;

void arrived() {
  for (const Whole document : SESSION::KEPT::arrived()) {
    if (!DOCUMENTS::GET::stands(document)) continue;
    if (SESSION::KEPT::give(document)) continue;
    DOCUMENTS::aim(
      document, DOCUMENTS::GET::picture(document).layers.back().number);
  }
}

auto shown() -> Vector<Whole> {
  Vector<Whole> all;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    const Whole document = REGIONS::GET::document(region);
    const Flag stands = *SPLIT::GET::view(region) != '\0' && document != 0;
    if (stands && !std::ranges::contains(all, document))
      all.push_back(document);
  }
  return all;
}

void compared() {
  const METRICS::Scope span(::SPAN);
  SESSION::KEPT::turn(::shown());
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = ::NAME, .stage = HEAD, .rank = ::ARRIVED, .turn = ::arrived}) &&
  VIEWS::offer(Turn{.name = ::NAME, .stage = AFTER, .turn = ::compared});

}  // namespace
