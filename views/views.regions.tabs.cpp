// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../text.hpp"
#include "split/split.hpp"
#include "views.frame.hpp"
#include "views.regions.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot UNNAMED = "picture.untitled";

auto origin(Whole document) -> String {
  const String &name = DOCUMENTS::GET::document(document).origin.name;
  return name.empty() ? PIXELS::TEXT::get(::UNNAMED) : name;
}

auto (*text)(Whole document) -> String = ::origin;

void turned() {
  Vector<SPLIT::Tab> tabs;
  for (const Whole document : DOCUMENTS::GET::all())
    tabs.push_back({document, ::text(document)});
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    SPLIT::tabs(region, tabs, REGIONS::GET::document(region));
}

const Flag filed =
  VIEWS::offer(Turn{.name = "regions", .stage = TURN, .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::REGIONS::named(auto (*name)(Whole document)->String) {
  ::text = name;
}
